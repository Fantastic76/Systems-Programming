#include "FileCrypto.h"

using namespace System;
using namespace System::IO;
using namespace System::Security::Cryptography;
using namespace System::Text;

namespace SD1Gui {

    namespace {
        const wchar_t* const WrongKeyMessage =
            L"Wrong key, or the encrypted file has been changed or damaged.";
        const wchar_t* const NotEncryptedMessage =
            L"This is not an SD1 encrypted file, or the file is damaged.";
    }

    array<Byte>^ FileCrypto::Magic()
    {
        return Encoding::ASCII->GetBytes(L"SD1ENC");
    }

    bool FileCrypto::IsEncrypted(String^ path)
    {
        FileStream^ stream = gcnew FileStream(path, FileMode::Open, FileAccess::Read, FileShare::ReadWrite);
        try {
            array<Byte>^ head = gcnew array<Byte>(MagicSize);
            return ReadFully(stream, head, MagicSize) == MagicSize && SameBytes(head, Magic());
        }
        finally {
            delete stream;
        }
    }

    void FileCrypto::Encrypt(String^ inPath, String^ outPath, String^ key)
    {
        RequireDifferentFiles(inPath, outPath);

        array<Byte>^ salt = RandomBytes(SaltSize);
        array<Byte>^ iv = RandomBytes(IvSize);
        array<Byte>^ aesKey;
        array<Byte>^ macKey;
        DeriveKeys(key, salt, aesKey, macKey);

        array<Byte>^ header = gcnew array<Byte>(HeaderSize);
        Buffer::BlockCopy(Magic(), 0, header, 0, MagicSize);
        header[MagicSize] = FormatVersion;
        Buffer::BlockCopy(salt, 0, header, MagicSize + 1, SaltSize);
        Buffer::BlockCopy(iv, 0, header, MagicSize + 1 + SaltSize, IvSize);

        Aes^ aes = CreateAes(aesKey, iv);
        HMACSHA256^ hmac = gcnew HMACSHA256(macKey);
        FileStream^ input = nullptr;
        FileStream^ output = nullptr;
        CryptoStream^ aesStream = nullptr;
        bool createdOutput = false;
        bool done = false;
        try {
            input = gcnew FileStream(inPath, FileMode::Open, FileAccess::Read, FileShare::Read, BufferSize);
            output = gcnew FileStream(outPath, FileMode::Create, FileAccess::Write, FileShare::None, BufferSize);
            createdOutput = true;

            output->Write(header, 0, HeaderSize);
            hmac->TransformBlock(header, 0, HeaderSize, nullptr, 0);

            // AES writes the ciphertext into a pass-through stream that also feeds it to the HMAC.
            CryptoStream^ macStream = gcnew CryptoStream(output, hmac, CryptoStreamMode::Write);
            aesStream = gcnew CryptoStream(macStream, aes->CreateEncryptor(), CryptoStreamMode::Write);
            input->CopyTo(aesStream, BufferSize);
            aesStream->FlushFinalBlock();               // also finishes macStream, i.e. the HMAC
            if (!macStream->HasFlushedFinalBlock)
                macStream->FlushFinalBlock();

            array<Byte>^ tag = hmac->Hash;
            output->Write(tag, 0, tag->Length);
            output->Flush();
            done = true;
        }
        finally {
            if (done) delete aesStream;                 // closes the stream chain
            if (input != nullptr) delete input;
            if (output != nullptr) delete output;
            delete hmac;
            delete aes;
            if (!done && createdOutput) TryDeleteFile(outPath);
        }
    }

    void FileCrypto::Decrypt(String^ inPath, String^ outPath, String^ key)
    {
        RequireDifferentFiles(inPath, outPath);

        FileStream^ input = gcnew FileStream(inPath, FileMode::Open, FileAccess::Read, FileShare::Read, BufferSize);
        FileStream^ output = nullptr;
        HMACSHA256^ hmac = nullptr;
        Aes^ aes = nullptr;
        CryptoStream^ aesStream = nullptr;
        bool createdOutput = false;
        bool done = false;
        try {
            long long cipherLength = input->Length - HeaderSize - TagSize;
            if (cipherLength <= 0 || cipherLength % AesBlockSize != 0)
                throw gcnew CryptographicException(gcnew String(NotEncryptedMessage));

            array<Byte>^ header = gcnew array<Byte>(HeaderSize);
            array<Byte>^ magic = gcnew array<Byte>(MagicSize);
            if (ReadFully(input, header, HeaderSize) != HeaderSize)
                throw gcnew CryptographicException(gcnew String(NotEncryptedMessage));
            Buffer::BlockCopy(header, 0, magic, 0, MagicSize);
            if (!SameBytes(magic, Magic()) || header[MagicSize] != FormatVersion)
                throw gcnew CryptographicException(gcnew String(NotEncryptedMessage));

            array<Byte>^ salt = gcnew array<Byte>(SaltSize);
            array<Byte>^ iv = gcnew array<Byte>(IvSize);
            Buffer::BlockCopy(header, MagicSize + 1, salt, 0, SaltSize);
            Buffer::BlockCopy(header, MagicSize + 1 + SaltSize, iv, 0, IvSize);
            array<Byte>^ aesKey;
            array<Byte>^ macKey;
            DeriveKeys(key, salt, aesKey, macKey);

            // 1) Check the HMAC first: a wrong key is reported before any output is written.
            hmac = gcnew HMACSHA256(macKey);
            hmac->TransformBlock(header, 0, HeaderSize, nullptr, 0);
            array<Byte>^ buffer = gcnew array<Byte>(BufferSize);
            long long left = cipherLength;
            while (left > 0) {
                int n = input->Read(buffer, 0, static_cast<int>(Math::Min(static_cast<long long>(BufferSize), left)));
                if (n <= 0) throw gcnew EndOfStreamException();
                hmac->TransformBlock(buffer, 0, n, nullptr, 0);
                left -= n;
            }
            hmac->TransformFinalBlock(buffer, 0, 0);
            array<Byte>^ tag = gcnew array<Byte>(TagSize);
            if (ReadFully(input, tag, TagSize) != TagSize || !SameBytes(tag, hmac->Hash))
                throw gcnew CryptographicException(gcnew String(WrongKeyMessage));

            // 2) Decrypt.
            aes = CreateAes(aesKey, iv);
            input->Position = HeaderSize;
            output = gcnew FileStream(outPath, FileMode::Create, FileAccess::Write, FileShare::None, BufferSize);
            createdOutput = true;
            aesStream = gcnew CryptoStream(output, aes->CreateDecryptor(), CryptoStreamMode::Write);
            left = cipherLength;
            while (left > 0) {
                int n = input->Read(buffer, 0, static_cast<int>(Math::Min(static_cast<long long>(BufferSize), left)));
                if (n <= 0) throw gcnew EndOfStreamException();
                aesStream->Write(buffer, 0, n);
                left -= n;
            }
            aesStream->FlushFinalBlock();
            done = true;
        }
        finally {
            if (done) delete aesStream;                 // closes 'output'
            delete input;
            if (output != nullptr) delete output;
            if (hmac != nullptr) delete hmac;
            if (aes != nullptr) delete aes;
            if (!done && createdOutput) TryDeleteFile(outPath);
        }
    }

    array<Byte>^ FileCrypto::RandomBytes(int count)
    {
        array<Byte>^ bytes = gcnew array<Byte>(count);
        RandomNumberGenerator^ rng = RandomNumberGenerator::Create();
        try {
            rng->GetBytes(bytes);
        }
        finally {
            delete rng;
        }
        return bytes;
    }

    void FileCrypto::DeriveKeys(String^ key, array<Byte>^ salt, array<Byte>^% aesKey, array<Byte>^% macKey)
    {
        if (String::IsNullOrEmpty(key))
            throw gcnew ArgumentException(L"The encryption key is empty.");

        Rfc2898DeriveBytes^ kdf = gcnew Rfc2898DeriveBytes(Encoding::UTF8->GetBytes(key), salt, Iterations,
                                                            HashAlgorithmName::SHA256);
        try {
            aesKey = kdf->GetBytes(32);
            macKey = kdf->GetBytes(32);
        }
        finally {
            delete kdf;
        }
    }

    Aes^ FileCrypto::CreateAes(array<Byte>^ key, array<Byte>^ iv)
    {
        Aes^ aes = Aes::Create();
        aes->Mode = CipherMode::CBC;
        aes->Padding = PaddingMode::PKCS7;
        aes->Key = key;                                 // 32 bytes -> AES-256
        aes->IV = iv;
        return aes;
    }

    int FileCrypto::ReadFully(Stream^ stream, array<Byte>^ buffer, int count)
    {
        int total = 0;
        while (total < count) {
            int n = stream->Read(buffer, total, count - total);
            if (n <= 0) break;
            total += n;
        }
        return total;
    }

    // Compares in constant time, so the check does not reveal how many bytes matched.
    bool FileCrypto::SameBytes(array<Byte>^ a, array<Byte>^ b)
    {
        if (a->Length != b->Length) return false;
        int diff = 0;
        for (int i = 0; i < a->Length; i++)
            diff |= a[i] ^ b[i];
        return diff == 0;
    }

    void FileCrypto::RequireDifferentFiles(String^ inPath, String^ outPath)
    {
        if (String::Equals(Path::GetFullPath(inPath), Path::GetFullPath(outPath), StringComparison::OrdinalIgnoreCase))
            throw gcnew IOException(L"The source and destination must be different files.");
    }

    void FileCrypto::TryDeleteFile(String^ path)
    {
        try {
            File::Delete(path);
        }
        catch (Exception^) {
            // best effort: a half-written file is only left behind if Windows refuses to delete it
        }
    }
}
