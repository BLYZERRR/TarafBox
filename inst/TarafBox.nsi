Unicode true
!include MUI2.nsh
!include x64.nsh
!include Sections.nsh
!include LogicLib.nsh
Name "TarafBox"
OutFile "..\pk\TarafBox-Installer.exe"
RequestExecutionLevel admin
SetCompressor /SOLID lzma
InstallDir "$PROGRAMFILES64\TarafBox"
BrandingText "TarafBox 3.0"
VIProductVersion "3.0.0.0"
VIAddVersionKey "ProductName" "TarafBox"
VIAddVersionKey "FileDescription" "Installer TarafBox"
VIAddVersionKey "FileVersion" "3.0.0"
VIAddVersionKey "LegalCopyright" "GPL-3.0"
!define MUI_ICON "icona.ico"
!define MUI_UNICON "icona.ico"
!define MUI_WELCOMEFINISHPAGE_BITMAP "lato.bmp"
!define MUI_UNWELCOMEFINISHPAGE_BITMAP "lato.bmp"
!define MUI_WELCOMEPAGE_TITLE "Benvenuto in TarafBox"
!define MUI_WELCOMEPAGE_TEXT "Installa TarafBox nelle cartelle che FL Studio e le altre DAW leggono da sole. Non devi copiare nulla a mano.$\r$\n$\r$\n$DAW$\r$\n$\r$\nChiudi la DAW prima di continuare."
!define MUI_FINISHPAGE_TITLE "TarafBox è installato"
!define MUI_FINISHPAGE_TEXT_LARGE
!define MUI_FINISHPAGE_TEXT "$FINE"
Var DAW
Var FINE
Var FL
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "Italian"
!define UK "Software\Microsoft\Windows\CurrentVersion\Uninstall\TarafBox"
!macro TROVA cartella nome
  ${If} ${FileExists} "${cartella}\*.*"
    ${If} $DAW == ""
      StrCpy $DAW "${nome}"
    ${Else}
      StrCpy $DAW "$DAW, ${nome}"
    ${EndIf}
  ${EndIf}
!macroend
Function .onInit
  ${IfNot} ${RunningX64}
    MessageBox MB_ICONSTOP "TarafBox richiede Windows a 64 bit."
    Abort
  ${EndIf}
  SetRegView 64
  SetShellVarContext all
  StrCpy $DAW ""
  !insertmacro TROVA "$PROGRAMFILES64\Image-Line" "FL Studio"
  !insertmacro TROVA "$PROGRAMFILES64\REAPER (x64)" "REAPER"
  !insertmacro TROVA "$PROGRAMFILES64\REAPER" "REAPER"
  !insertmacro TROVA "$APPDATA\Ableton" "Ableton Live"
  !insertmacro TROVA "$PROGRAMFILES64\Steinberg" "Cubase / Nuendo"
  !insertmacro TROVA "$PROGRAMFILES64\PreSonus" "Studio One"
  !insertmacro TROVA "$PROGRAMFILES64\Bitwig Studio" "Bitwig Studio"
  !insertmacro TROVA "$PROGRAMFILES64\Cakewalk" "Cakewalk"
  StrCpy $FL "0"
  ${If} ${FileExists} "$PROGRAMFILES64\Image-Line\*.*"
    StrCpy $FL "1"
  ${EndIf}
  ${If} $DAW == ""
    StrCpy $DAW "Non ho trovato DAW nelle cartelle abituali: installo comunque nella cartella VST3 standard di Windows."
  ${Else}
    StrCpy $DAW "DAW trovate su questo computer: $DAW."
  ${EndIf}
  ${If} $FL == "1"
    StrCpy $FINE "In FL Studio:$\r$\n1. Apri Options > Manage plugins.$\r$\n2. Premi Find installed plugins.$\r$\n3. Cerca TarafBox e mettilo in uno slot effetti del Mixer, sulla traccia dove entra la chitarra.$\r$\n$\r$\nUsa il driver ASIO della tua scheda con buffer 64 o 128."
  ${Else}
    StrCpy $FINE "Apri la tua DAW e fai la scansione dei plugin VST3. Poi metti TarafBox come effetto sulla traccia della chitarra.$\r$\n$\r$\nUsa il driver ASIO della tua scheda con buffer 64 o 128."
  ${EndIf}
FunctionEnd
Section "Plugin VST3 (FL Studio, Ableton, Cubase, REAPER...)" S1
  SectionIn RO
  SetOutPath "$INSTDIR"
  File "LEGGIMI.txt"
  File "LICENZE.txt"
  RMDir /r "$COMMONFILES64\VST3\TarafBox.vst3"
  Delete "$COMMONFILES64\VST3\TarafBox.vst3"
  ClearErrors
  SetOutPath "$COMMONFILES64\VST3\TarafBox.vst3\Contents\x86_64-win"
  File "..\build\win\bin\TarafBox.vst3\Contents\x86_64-win\TarafBox.vst3"
  IfErrors 0 +3
    MessageBox MB_ICONEXCLAMATION "Non riesco a scrivere il plugin. Chiudi la DAW e riprova."
    Abort
  WriteUninstaller "$INSTDIR\Disinstalla.exe"
  WriteRegStr HKLM "${UK}" "DisplayName" "TarafBox"
  WriteRegStr HKLM "${UK}" "DisplayVersion" "3.0.0"
  WriteRegStr HKLM "${UK}" "Publisher" "TarafBox"
  WriteRegStr HKLM "${UK}" "DisplayIcon" "$INSTDIR\Disinstalla.exe"
  WriteRegStr HKLM "${UK}" "UninstallString" '"$INSTDIR\Disinstalla.exe"'
  WriteRegDWORD HKLM "${UK}" "NoModify" 1
  WriteRegDWORD HKLM "${UK}" "NoRepair" 1
SectionEnd
Section /o "Plugin CLAP (Bitwig, REAPER, FL Studio recenti)" S2
  SetOutPath "$COMMONFILES64\CLAP"
  File "..\build\win\bin\TarafBox.clap"
SectionEnd
Section "Uninstall"
  SetRegView 64
  RMDir /r "$COMMONFILES64\VST3\TarafBox.vst3"
  Delete "$COMMONFILES64\CLAP\TarafBox.clap"
  Delete "$INSTDIR\LEGGIMI.txt"
  Delete "$INSTDIR\LICENZE.txt"
  Delete "$INSTDIR\Disinstalla.exe"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "${UK}"
SectionEnd
!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
  !insertmacro MUI_DESCRIPTION_TEXT ${S1} "Il plugin nella cartella VST3 standard, letta da tutte le DAW."
  !insertmacro MUI_DESCRIPTION_TEXT ${S2} "Formato alternativo. Se non sai cos'è, lascialo spento."
!insertmacro MUI_FUNCTION_DESCRIPTION_END
