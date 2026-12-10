; Installer for SD1 v1.0 (Windows Forms version) - Inno Setup 6.3 or newer (https://jrsoftware.org/isdl.php).
;
; 1. Build the solution in Visual Studio: configuration Release, platform x64 (creates ..\bin\x64\Release\SD1.exe).
; 2. Open this file in the Inno Setup Compiler and press Ctrl+F9 (or run build-installer.cmd, which does both steps).
; 3. The installer is written to Output\SD1_Setup_1.0.exe.
;
; SD1.exe is installed to:  C:\Program Files\VVK\Pablo_Del_Cano\SD1.exe

#define AppName       "SD1 - Student sorting and grouping"
#define AppShortName  "SD1"
#define AppVersion    "1.0"
#define AppPublisher  "VVK"
#define AppAuthor     "Pablo Del Caño"
#define AuthorFolder  "Pablo_Del_Cano"
#define AppExeName    "SD1.exe"
#define BuildDir      "..\bin\x64\Release"

[Setup]
AppId={{6D36176E-9F50-4DD3-A6F1-BB1E640F4A4E}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
; Creator of the program (shown in "Installed apps" / "Programs and Features" and in the setup file's properties)
AppPublisher={#AppPublisher}
AppContact={#AppAuthor}
AppComments=Created by {#AppAuthor} ({#AppPublisher})
AppCopyright=Copyright (C) 2026 {#AppAuthor}
VersionInfoVersion=1.0.0.0
VersionInfoCompany={#AppPublisher}
VersionInfoDescription={#AppName} Setup
VersionInfoProductName={#AppShortName}
VersionInfoProductVersion={#AppVersion}
VersionInfoCopyright=Copyright (C) 2026 {#AppAuthor}
; Installation folder: C:\Program Files\VVK\Pablo_Del_Cano
DefaultDirName={commonpf64}\{#AppPublisher}\{#AuthorFolder}
DisableDirPage=no
DefaultGroupName={#AppPublisher}\{#AppShortName}
DisableProgramGroupPage=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
LicenseFile=..\LICENSE
SetupIconFile=..\gui\app.ico
UninstallDisplayIcon={app}\{#AppExeName}
UninstallDisplayName={#AppName}
OutputDir=Output
OutputBaseFilename=SD1_Setup_{#AppVersion}
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "{#BuildDir}\{#AppExeName}"; DestDir: "{app}"; Flags: ignoreversion
; Visual C++ runtime DLLs that the Release build copies next to SD1.exe (app-local deployment)
Source: "{#BuildDir}\*.dll"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist
Source: "..\README.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\LICENSE"; DestDir: "{app}"; DestName: "LICENSE.txt"; Flags: ignoreversion

[Icons]
Name: "{group}\{#AppShortName}"; Filename: "{app}\{#AppExeName}"; Comment: "{#AppName}"
Name: "{group}\{cm:UninstallProgram,{#AppShortName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#AppShortName}"; Filename: "{app}\{#AppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#AppExeName}"; Description: "{cm:LaunchProgram,{#AppShortName}}"; Flags: nowait postinstall skipifsilent

[Code]
// SD1 is a .NET Framework 4.8 program (built into Windows 10 1903 and newer, and Windows 11).
function InitializeSetup(): Boolean;
begin
  Result := IsDotNetInstalled(net48, 0);
  if not Result then
    SuppressibleMsgBox('SD1 needs the Microsoft .NET Framework 4.8.' + #13#10 + #13#10 +
      'Install it from https://dotnet.microsoft.com/download/dotnet-framework/net48 and run this setup again.',
      mbCriticalError, MB_OK, IDOK);
end;
