![TarafBox](foto/copertina.jpg)

# TarafBox 3.0

Ampli, pedali e casse per chitarra. Gratuito, per Windows e Mac.

**[Scarica l'ultima versione](https://github.com/BLYZERRR/TarafBox/releases/latest)**

- Cinque ampli: Limpido, Ambra, Cristallo, Velluto, Rubino
- Sei pedali: compressore, boost, overdrive, modulazione, delay, riverbero
- Cassa con microfono da trascinare
- 40 preset e accordatore a tutto schermo
- VST3 e CLAP per Windows; Audio Unit, VST3 e CLAP per Mac (Apple Silicon e Intel)

![Interfaccia](foto/interfaccia.jpg)

## Installazione

**Windows:** apri `TarafBox-Installer.exe`. Il file non è firmato: se compare l'avviso, scegli "Ulteriori informazioni" e poi "Esegui comunque". In FL Studio: Options > Manage plugins > Find installed plugins.

**Mac:** apri `TarafBox-Mac.pkg`. Se il Mac lo blocca: Impostazioni di Sistema > Privacy e sicurezza > Apri comunque.

## Compilare dai sorgenti

    git clone https://github.com/DISTRHO/DPF.git && cd DPF && git checkout b2db699be0a10fb06690313ac5e097bfb4fe5d66 && git submodule update --init --recursive && cd ..
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build

Su Mac aggiungi `"-DTB_TARGETS=vst3;clap;au"`.

## Licenza

GPL-3.0. Crediti completi in [LICENZE.txt](LICENZE.txt).
