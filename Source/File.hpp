#pragma once

namespace mcview {

inline std::filesystem::path PathFromFile(juce::File const &file) {
#if defined(_WIN32)
  return std::filesystem::path(file.getFullPathName().toWideCharPointer());
#else
  return std::filesystem::path(file.getFullPathName().toStdString());
#endif
}

static juce::File DefaultJavaSaveDirectory() {
  using namespace juce;
#if JUCE_WINDOWS
  return File::getSpecialLocation(File::userApplicationDataDirectory).getChildFile(".minecraft").getChildFile("saves");
#elif JUCE_LINUX
  return File::getSpecialLocation(File::userHomeDirectory).getChildFile(".minecraft").getChildFile("saves");
#else
  File library = File::getSpecialLocation(File::userHomeDirectory).getParentDirectory().getParentDirectory().getParentDirectory();
  return library.getChildFile("Application Support").getChildFile("minecraft").getChildFile("saves");
#endif
}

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

static juce::File DefaultBedrockSaveDirectory() {
#if JUCE_WINDOWS
  auto userApplicationDataDirectory = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory);
  auto users = userApplicationDataDirectory.getChildFile("Minecraft Bedrock").getChildFile("Users");
  if (auto worlds = FindBedrockUserWorldsDirectory(users); worlds != juce::File()) { // REPLACED inline loop with helper call to avoid code duplication
    return worlds;
  }
  return userApplicationDataDirectory
      .getParentDirectory()
      .getChildFile("Local")
      .getChildFile("Packages")
      .getChildFile("Microsoft.MinecraftUWP_8wekyb3d8bbwe")
      .getChildFile("LocalState")
      .getChildFile("games")
      .getChildFile("com.mojang")
      .getChildFile("minecraftWorlds");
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
#else
  return juce::File();
#endif
}

static juce::File TempDirectory() {
#if JUCE_WINDOWS || JUCE_LINUX //better
  return juce::File::getSpecialLocation(juce::File::SpecialLocationType::tempDirectory).getChildFile("mcview");
#else
  return juce::File::getSpecialLocation(juce::File::SpecialLocationType::tempDirectory);
#endif
}

static juce::File CacheDirectory() {
  return TempDirectory().getChildFile("cache");
}

static juce::File WorkingDirectory() {
  return TempDirectory().getChildFile("runtime");
}

} // namespace mcview
