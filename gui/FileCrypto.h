#pragma once

namespace SD1Gui {

    // Encryption and decryption of student files with the key entered in the Key menu.
    //
    // Encrypted file layout:
    //   "SD1ENC" | format version (1 byte) | salt (16 bytes) | IV (16 bytes) | ciphertext | HMAC (32 bytes)
    // The key typed by the user is stretched with PBKDF2-HMAC-SHA256 (100 000 iterations, random salt)
    // into a 256-bit AES key and a 256-bit HMAC key. The data is encrypted with AES-256-CBC and the
    // whole file is protected by HMAC-SHA256, so a wrong key or a changed file is always detected
    // before anything is decrypted.
    public ref class FileCrypto abstract sealed
    {
    public:
        // Extension used for encrypted student files.
        literal System::String^ Extension = ".enc";

        // True if the file starts with the SD1 encrypted-file signature.
        static bool IsEncrypted(System::String^ path);

        static void Encrypt(System::String^ inPath, System::String^ outPath, System::String^ key);

        // Throws CryptographicException if the key is wrong or the file was changed or damaged.
        static void Decrypt(System::String^ inPath, System::String^ outPath, System::String^ key);

    private:
        literal int MagicSize = 6;
        literal int SaltSize = 16;
        literal int IvSize = 16;
        literal int HeaderSize = MagicSize + 1 + SaltSize + IvSize;
        literal int TagSize = 32;
        literal int AesBlockSize = 16;
        literal int Iterations = 100000;
        literal int BufferSize = 1 << 20;
        literal System::Byte FormatVersion = 1;

        static cli::array<System::Byte>^ Magic();
        static cli::array<System::Byte>^ RandomBytes(int count);
        static void DeriveKeys(System::String^ key, cli::array<System::Byte>^ salt,
                               cli::array<System::Byte>^% aesKey, cli::array<System::Byte>^% macKey);
        static System::Security::Cryptography::Aes^ CreateAes(cli::array<System::Byte>^ key, cli::array<System::Byte>^ iv);
        static int ReadFully(System::IO::Stream^ stream, cli::array<System::Byte>^ buffer, int count);
        static bool SameBytes(cli::array<System::Byte>^ a, cli::array<System::Byte>^ b);
        static void RequireDifferentFiles(System::String^ inPath, System::String^ outPath);
        static void TryDeleteFile(System::String^ path);
    };
}
