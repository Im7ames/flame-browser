[Setup]
AppId=org.flame.browser
AppName=Flame
AppVersion={#ReleaseVersion}
DefaultDirName={localappdata}\Programs\Flame
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
DefaultGroupName=Flame
OutputBaseFilename=Flame-windows
SetupIconFile={#Payload}\resources\servo.ico
Compression=lzma2
SolidCompression=yes
UninstallDisplayIcon={app}\servoshell.exe

[Files]
Source: "{#Payload}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\Flame"; Filename: "{app}\servoshell.exe"

[Run]
Filename: "{app}\servoshell.exe"; Description: "Launch Flame"; Flags: postinstall nowait skipifsilent
