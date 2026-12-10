[Setup]
AppId=org.flame.browser
AppName=Flame
AppVersion={#ReleaseVersion}
DefaultDirName={localappdata}\Programs\Flame
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
DefaultGroupName=Flame
OutputBaseFilename=Flame
VersionInfoProductName=Flame
VersionInfoDescription=Flame Installer
SetupIconFile={#Payload}\resources\servo.ico
Compression=lzma2
SolidCompression=yes
UninstallDisplayIcon={app}\Flame.exe

[Files]
Source: "{#Payload}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\Flame"; Filename: "{app}\Flame.exe"

[InstallDelete]
Type: files; Name: "{app}\servoshell.exe"

[Run]
Filename: "{app}\Flame.exe"; Flags: nowait; Check: IsFlameUpdate

[Code]
function IsFlameUpdate(): Boolean;
begin
  Result := ExpandConstant('{param:FLAMEUPDATE|0}') = '1';
end;

[Run]
Filename: "{app}\Flame.exe"; Description: "Launch Flame"; Flags: postinstall nowait skipifsilent
