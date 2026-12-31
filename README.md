# TarafBox 3.0 (GPL-3.0)

    git clone https://github.com/DISTRHO/DPF.git && cd DPF && git checkout b2db699be0a10fb06690313ac5e097bfb4fe5d66 && git submodule update --init --recursive && cd ..
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build

Su Mac aggiungi `"-DTB_TARGETS=vst3;clap;au"` per l'Audio Unit di Logic. Su GitHub il workflow `mac.yml` crea da solo `TarafBox-Mac.pkg`.
