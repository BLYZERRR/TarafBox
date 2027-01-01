![Herta](foto/copertina.jpg)

# Herta 4.1

Cinque plugin gratuiti per Windows e Mac. Interfaccia in italiano, rumeno e inglese.

| Plugin | A cosa serve |
| --- | --- |
| **Herta** | Ampli, pedali e casse per chitarra: 10 ampli, 5 casse, corpo acustico, due microfoni da spostare, caricatore di IR, 60 preset |
| **Herta Voce** | Canale completo per la voce: intonazione, pulizia, tono, compressore, doppie voci, spazio |
| **Herta Tasti** | Strumento: pianoforti, archi, lead, bassi digitali e 808 |
| **Herta Batteria** | Mix completo per batteria |
| **Herta Jam** | Batteria, basso e tastiere a tempo col progetto, nella tonalità che suoni |

**[Scarica l'ultima versione](https://github.com/BLYZERRR/TarafBox/releases/latest)**

![Interfaccia](foto/interfaccia.jpg)

## Installazione

Ogni plugin ha anche il suo installer singolo: `Herta-Chitarra`, `Herta-Tasti`, `Herta-Voce`, `Herta-Batteria`, `Herta-Jam`.

**Windows:** apri `Herta-Installer.exe`. Il file non è firmato: se compare l'avviso, scegli "Ulteriori informazioni" e poi "Esegui comunque". In FL Studio: Options > Manage plugins > Find installed plugins.

**Mac:** apri `Herta-Mac.pkg`. Se il Mac lo blocca: Impostazioni di Sistema > Privacy e sicurezza > Apri comunque.

## Compilare dai sorgenti

    git clone https://github.com/DISTRHO/DPF.git && cd DPF && git checkout b2db699be0a10fb06690313ac5e097bfb4fe5d66 && git submodule update --init --recursive && cd ..
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build

Su Mac aggiungi `"-DTB_TARGETS=vst3;clap;au"`.

## Licenza

GPL-3.0. Crediti completi in [LICENZE.txt](LICENZE.txt).
