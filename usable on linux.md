(NOTHING WAS DELETED ONLY ADDITIONS)
# File.hpp
l17
#elif JUCE_LINUX
l18
  return File::getSpecialLocation(File::userHomeDirectory).getChildFile(".minecraft").getChildFile("saves");

## Bedrock support (non native but cool) (OPTIONAL BTW)
### in windows here was a : 
  if (users.exists() && users.isDirectory()) {
    juce::DirectoryIterator itr(users, false, "*", juce::File::findDirectories);
    juce::String userId;
    juce::String const digits = "0123456789";
    while (itr.next()) {
      auto sub = itr.getFile();
      auto n = sub.getFileName();
      if (n == u8"Shared") {
        continue;
      }
      if (n.startsWith("-")) {
        // Not sure if negative userId exists
        if (n.length() == 1) {
          continue;
        }
        if (!n.substring(1).containsOnly(digits)) {
          continue;
        }
      } else {
        if (!n.containsOnly(digits)) {
          continue;
        }
      }
      auto moj = sub.getChildFile("games").getChildFile("com.mojang");
      if (!moj.exists() || !moj.isDirectory()) {
        continue;
      }
      userId = n;
      break;
    }
    if (userId.isNotEmpty()) {
      return users.getChildFile(userId).getChildFile("games").getChildFile("com.mojang").getChildFile("minecraftWorlds");
    }
  }

### it was moved to another fonction bc it will be reused : 
l25
static juce::File FindBedrockUserWorldsDirectory(juce::File const &users) { // extracted helper to reuse Users/<id>/games/com.mojang lookup on both windows and linux flarial
  if (users.exists() && users.isDirectory()) {
    juce::DirectoryIterator itr(users, false, "*", juce::File::findDirectories);
    juce::String userId;
    juce::String const digits = "0123456789";
    while (itr.next()) {
      auto sub = itr.getFile();
      auto n = sub.getFileName();
      if (n == u8"Shared") {
        continue;
      }
      if (n.startsWith("-")) {
        // Not sure if negative userId exists
        if (n.length() == 1) {
          continue;
        }
        if (!n.substring(1).containsOnly(digits)) {
          continue;
        }
      } else {
        if (!n.containsOnly(digits)) {
          continue;
        }
      }
      auto moj = sub.getChildFile("games").getChildFile("com.mojang");
      if (!moj.exists() || !moj.isDirectory()) {
        continue;
      }
      userId = n;
      break;
    }
    if (userId.isNotEmpty()) {
      return users.getChildFile(userId).getChildFile("games").getChildFile("com.mojang").getChildFile("minecraftWorlds");
    }
  }
  return juce::File();
}

### then we use it in 
l67 (six.. roku nana)
  if (auto worlds = FindBedrockUserWorldsDirectory(users); worlds != juce::File()) { // REPLACED inline loop with helper call to avoid code duplication
    return worlds;
  }
l79
#elif JUCE_LINUX
  auto home = juce::File::getSpecialLocation(juce::File::userHomeDirectory); // to resolve /home/<user> once for all linux bedrock paths
  auto localShare = home.getChildFile(".local").getChildFile("share"); //to resolve ~/.local/share for native mcpelauncher and flarial (slop thuing)
  juce::File candidates[] = { // list of standard mcpelauncher world paths in priority order
      localShare.getChildFile("mcpelauncher").getChildFile("games").getChildFile("com.mojang").getChildFile("minecraftWorlds"), // Added native mcpelauncher worlds path
      home.getChildFile(".var").getChildFile("app").getChildFile("io.mrarm.mcpelauncher").getChildFile("data").getChildFile("mcpelauncher").getChildFile("games").getChildFile("com.mojang").getChildFile("minecraftWorlds"), // flatpak mcpelauncher worlds path
  };
  for (auto const &dir : candidates) { // oop to check if native or flatpak mcpelauncher worlds directory exists at all
    if (dir.exists() && dir.isDirectory()) {
      return dir;
    }
  }
  auto flarialUsers = localShare.getChildFile("Flarial/Linux/compatdata/pfx/drive_c/users/steamuser/AppData/Roaming/Minecraft Bedrock/Users"); // added flarial wine/proton prefix Users directory
  if (auto worlds = FindBedrockUserWorldsDirectory(flarialUsers); worlds != juce::File()) { // scans flarial Users/* directory using the shared numeric userId helper
    return worlds;
  }
  return candidates[0];

## other things
l102
#if JUCE_WINDOWS || JUCE_LINUX //better

# Settings.hpp
l213
#elif JUCE_LINUX // added so linux uses standard XDG config (~/.config/mcview) instead of macOS's Application Support thing
l214
    return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getChildFile("mcview"); // also supports ~/.var/app/<app-id>/config/mcview in Flatpak

# LeftPanel.hpp //optional not added
//to make .folders visible in the file manager 
//turns out its not needed besides in very specific cases bc JUCE actually CANNOT do that it canot force visible
l123 (1 2 3)
#if JUCE_MAC || JUCE_LINUX
l232
#if JUCE_LINUX
    flags = flags | juce::FileBrowserComponent::showsHiddenFiles;
#endif
l248
#if JUCE_LINUX
    flags = flags | juce::FileBrowserComponent::showsHiddenFiles;
#endif



# to build

git clone -b linuxtest --recurse-submodules https://github.com/chrisalexdev/mcview
cd mcview
ln -s CMake cmake
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)

cd mcview/build/mcview_artefacts/Release/
./mcview 