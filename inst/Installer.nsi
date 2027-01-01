Unicode true
!include MUI2.nsh
!include x64.nsh
!include Sections.nsh
!include LogicLib.nsh
 !define CHN "Chitarra"
!ifdef SOLO
 !if "${SOLO}" == "CH"
  !define PN "${P}"
  !define PB "${P}"
  !define PF "${P}-${CHN}"
  !define ID "${P} ${CHN}"
 !else
  !define PN "${P} ${SOLO}"
  !define PB "${P}${SOLO}"
  !define PF "${P}-${SOLO}"
  !define ID "${P} ${SOLO}"
 !endif
!else
 !define PN "${P}"
 !define PF "${P}"
 !define ID "${P}"
!endif
 !define SYN "Tasti"
 !define T_PED0 " Se entri da una pedaliera con ampli acceso, scegli IN: PEDALIERA."
 !define TD1 "3. Cerca ${PN} e mettilo in uno slot del Mixer, sulla traccia giusta."
 !define TD1S "3. Cerca ${PN} e aggiungilo al Channel Rack: è uno strumento."
 !define TD2 "Poi metti ${PN} come effetto sulla traccia giusta."
 !define TD2S "Poi aggiungi ${PN} come strumento su una traccia MIDI."
!ifdef SOLO
 !if "${SOLO}" == "${SYN}"
  !define T_DOVE "${TD1S}"
  !define T_DOVE2 "${TD2S}"
 !endif
!endif
!if "${PN}" == "${P}"
 !define T_PED "${T_PED0}"
!else
 !define T_PED ""
!endif
!ifndef T_DOVE
 !define T_DOVE "${TD1}"
 !define T_DOVE2 "${TD2}"
!endif
 !define N3 "Tasti"
 !define N4 "Batteria"
 !define T_SV "Herta Voce: canale completo per la voce"
 !define T_ST "Herta Tasti: pianoforti, archi, lead, bassi, 808"
 !define T_SB "Herta Batteria: mix completo per batteria"
 !define T_SJ "Herta Jam: la band che ti segue"
 !define LNG "Italian"
 !define T_BENV "Benvenuto in ${ID}"
 !define T_BTXT "Installa ${ID} nelle cartelle che FL Studio e le altre DAW leggono da sole. Non devi copiare nulla a mano."
 !define T_CHIUDI "Chiudi la DAW prima di continuare."
 !define T_FINT "${ID} è installato"
 !define T_B64 "Serve Windows a 64 bit."
 !define T_NODAW "Non ho trovato DAW nelle cartelle abituali: installo comunque nella cartella VST3 standard di Windows."
 !define T_SIDAW "DAW trovate su questo computer:"
 !define T_FL "In FL Studio:$\r$\n1. Apri Options > Manage plugins.$\r$\n2. Premi Find installed plugins.$\r$\n${T_DOVE}$\r$\n$\r$\nUsa il driver ASIO della tua scheda con buffer 64 o 128.${T_PED}"
 !define T_ALTRE "Apri la tua DAW e fai la scansione dei plugin VST3. ${T_DOVE2}$\r$\n$\r$\nUsa il driver ASIO della tua scheda con buffer 64 o 128."
 !define T_ERR "Non riesco a scrivere il plugin. Chiudi la DAW e riprova."
 !define T_S1 "Herta: ampli, pedali e casse per chitarra"
 !define T_S2 "Anche in formato CLAP (Bitwig, REAPER)"
 !define T_D1 "-"
 !define T_D2 "-"
!ifdef SOLO
 !if "${SOLO}" == "CH"
  !define PT "${T_S1}"
 !else if "${SOLO}" == "Voce"
  !define PT "${T_SV}"
 !else if "${SOLO}" == "Jam"
  !define PT "${T_SJ}"
 !else if "${SOLO}" == "${N3}"
  !define PT "${T_ST}"
 !else
  !define PT "${T_SB}"
 !endif
!endif
Name "${ID}"
OutFile "..\pk\${PF}-Installer.exe"
RequestExecutionLevel admin
ManifestDPIAware true
SetCompressor /SOLID lzma
InstallDir "$PROGRAMFILES64\${ID}"
BrandingText "${ID} 4.1"
VIProductVersion "4.1.0.0"
VIAddVersionKey "ProductName" "${ID}"
VIAddVersionKey "FileDescription" "Installer ${ID}"
VIAddVersionKey "FileVersion" "4.1.0"
VIAddVersionKey "LegalCopyright" "GPL-3.0"
!define MUI_ICON "${P}.ico"
!define MUI_UNICON "${P}.ico"
!define MUI_WELCOMEFINISHPAGE_BITMAP "${P}.bmp"
!define MUI_UNWELCOMEFINISHPAGE_BITMAP "${P}.bmp"
!define MUI_WELCOMEPAGE_TITLE "${T_BENV}"
!define MUI_WELCOMEPAGE_TEXT "${T_BTXT}$\r$\n$\r$\n$DAW$\r$\n$\r$\n${T_CHIUDI}"
!define MUI_FINISHPAGE_TITLE "${T_FINT}"
!define MUI_FINISHPAGE_TEXT_LARGE
!define MUI_FINISHPAGE_TEXT "$FINE"
Var DAW
Var FINE
Var FL
!define MUI_COMPONENTSPAGE_NODESC
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "${LNG}"
!define UK "Software\Microsoft\Windows\CurrentVersion\Uninstall\${ID}"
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
    MessageBox MB_ICONSTOP "${T_B64}"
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
    StrCpy $DAW "${T_NODAW}"
  ${Else}
    StrCpy $DAW "${T_SIDAW} $DAW."
  ${EndIf}
  ${If} $FL == "1"
    StrCpy $FINE "${T_FL}"
  ${Else}
    StrCpy $FINE "${T_ALTRE}"
  ${EndIf}
FunctionEnd
Var CLAPOK
!macro METTI NOME BIN
  RMDir /r "$COMMONFILES64\VST3\${NOME}.vst3"
  ClearErrors
  SetOutPath "$COMMONFILES64\VST3\${NOME}.vst3\Contents\x86_64-win"
  File "/oname=${NOME}.vst3" "..\build\win\bin\${BIN}.vst3\Contents\x86_64-win\${BIN}.vst3"
  ${If} ${Errors}
    MessageBox MB_ICONEXCLAMATION "${T_ERR}"
    Abort
  ${EndIf}
  ${If} $CLAPOK == "1"
    SetOutPath "$COMMONFILES64\CLAP"
    File "/oname=${NOME}.clap" "..\build\win\bin\${BIN}.clap"
  ${EndIf}
!macroend
Section "-base"
  StrCpy $CLAPOK "0"
  !ifdef SOLO
  ${If} ${SectionIsSelected} 2
!else
  ${If} ${SectionIsSelected} 6
!endif
    StrCpy $CLAPOK "1"
  ${EndIf}
  SetOutPath "$INSTDIR"
  File "/oname=LEGGIMI.txt" "LEGGIMI-${P}.txt"
  File "LICENZE.txt"
  WriteUninstaller "$INSTDIR\Disinstalla.exe"
  WriteRegStr HKLM "${UK}" "DisplayName" "${ID}"
  WriteRegStr HKLM "${UK}" "DisplayVersion" "4.1.0"
  WriteRegStr HKLM "${UK}" "Publisher" "Herta"
  WriteRegStr HKLM "${UK}" "DisplayIcon" "$INSTDIR\Disinstalla.exe"
  WriteRegStr HKLM "${UK}" "UninstallString" '"$INSTDIR\Disinstalla.exe"'
  WriteRegDWORD HKLM "${UK}" "NoModify" 1
  WriteRegDWORD HKLM "${UK}" "NoRepair" 1
SectionEnd
!ifdef SOLO
Section "${PT}" S1
  SectionIn RO
  !insertmacro METTI "${PN}" "${PB}"
SectionEnd
!else
Section "${T_S1}" S1
  !insertmacro METTI "${P}" "${P}"
SectionEnd
Section "${T_SV}" SV
  !insertmacro METTI "${P} Voce" "${P}Voce"
SectionEnd
Section "${T_ST}" ST
  !insertmacro METTI "${P} ${N3}" "${P}${N3}"
SectionEnd
Section "${T_SB}" SB
  !insertmacro METTI "${P} ${N4}" "${P}${N4}"
SectionEnd
Section "${T_SJ}" SJ
  !insertmacro METTI "${P} Jam" "${P}Jam"
SectionEnd
!endif
Section /o "${T_S2}" S2
SectionEnd
Section "Uninstall"
  SetRegView 64
!ifdef SOLO
  RMDir /r "$COMMONFILES64\VST3\${PN}.vst3"
  Delete "$COMMONFILES64\CLAP\${PN}.clap"
!else
  RMDir /r "$COMMONFILES64\VST3\${P}.vst3"
  Delete "$COMMONFILES64\CLAP\${P}.clap"
  RMDir /r "$COMMONFILES64\VST3\${P} Voce.vst3"
  Delete "$COMMONFILES64\CLAP\${P} Voce.clap"
  RMDir /r "$COMMONFILES64\VST3\${P} ${N3}.vst3"
  Delete "$COMMONFILES64\CLAP\${P} ${N3}.clap"
  RMDir /r "$COMMONFILES64\VST3\${P} ${N4}.vst3"
  Delete "$COMMONFILES64\CLAP\${P} ${N4}.clap"
  RMDir /r "$COMMONFILES64\VST3\${P} Jam.vst3"
  Delete "$COMMONFILES64\CLAP\${P} Jam.clap"
!endif
  Delete "$INSTDIR\LEGGIMI.txt"
  Delete "$INSTDIR\LICENZE.txt"
  Delete "$INSTDIR\Disinstalla.exe"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "${UK}"
SectionEnd
