(NOTHING WAS DELETED ONLY ADDITIONS)
# CMakeLists.txt
l107
  #Resource/Shader/tile.vert #damn sS
l108
  #Resource/Shader/color.frag
l109
  Resource/shader/tile.vert
l110
  Resource/shader/color.frag

l196
    $<$<PLATFORM_ID:Linux>:atomic> #for linux
l199 //optional, did not do
    juce::juce_recommended_lto_flags #bothers it apparently, may comment

# PNGWriter.cpp
l687
  //png_destroy_write_struct(&pngWriteStruct, &pngInfoStruct); // for linux and also safe for other platforms!!!!!!!!
l688
  png_destroy_write_struct((png_structpp)&pngWriteStruct, (png_infopp)&pngInfoStruct);



# to build

git clone -b linuxtest --recurse-submodules https://github.com/chrisalexdev/mcview
cd mcview
ln -s CMake cmake
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)

cd mcview/build/mcview_artefacts/Release/
./mcview 



# build info

from that point everything works but only by adding world directories, the default dirs being broken for linux
technically the configs are in home/USER/.config/Application Support/.mcview but its not standard practice, them being :
USER/.config/mcview 
without the dot .  or 
USER/.mcview 
^= minecraft does this but avoid this its not pro

the official unofficial minecraft bedrock port for linux uses those :
https://minecraft-linux.github.io/faq/index.html#where-are-my-worlds
(in USER*)
Linux: ~/.local/share/mcpelauncher/games/com.mojang/minecraftWorlds
Linux (Flatpak): ~/.var/app/io.mrarm.mcpelauncher/data/mcpelauncher/games/com.mojang/minecraftWorlds
flarial (ai slop) stores at
~/.local/share/Flarial/Linux/compatdata/pfx/drive_c/users/steamuser/AppData/Roaming/Minecraft Bedrock/Users/*/games/com.mojang/minecraftWorlds