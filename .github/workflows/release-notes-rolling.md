This is a rolling release built from the latest commit. Before you use these builds, **make sure to backup your data, especially the save states!**

Save states are constantly evolving and are only guaranteed to be compatible on stable (numbered) releases.
The file format may be changed without notice, so be careful when using save states from rolling releases.

You can find the changelog for this build [here](https://github.com/ymir-emu/Ymir/blob/@COMMIT@/CHANGELOG.md).

> [!NOTE]
> It may take a while for the packages to be published in rolling releases. Please be patient!
> The build process creates the release first, then uploads packages into it.
> You can check the build progress [here](https://github.com/ymir-emu/Ymir/actions/runs/@ACTIONS_RUN_ID@).

> [!NOTE]
> Rolling builds include experimental and in-development features that may not work properly.
> When reporting issues, make sure to include the version number (Help > About > Copy version).

> [!IMPORTANT]
> It is recommended to install the latest GPU drivers in order to use Direct3D or Vulkan:
> - Nvidia: [Find your GPU here](https://www.nvidia.com/Download/index.aspx?lang=en-us) or [use the Nvidia App to update drivers automatically](https://www.nvidia.com/en-us/software/nvidia-app/)
> - AMD: [Find your GPU or CPU here](https://www.amd.com/en/support) or use the download buttons at the top to update drivers automatically
> - Intel: [Find your GPU or CPU here](https://www.intel.com/content/www/us/en/download-center/home.html)
>
> Windows users: install the latest [Microsoft Visual C++ Redistributable package](https://learn.microsoft.com/en-us/cpp/windows/latest-supported-vc-redist) ([x86_64 installer](https://aka.ms/vc14/vc_redist.x64.exe), [AArch64/ARM64 installer](https://aka.ms/vc14/vc_redist.arm64.exe)) before running the emulator. This is **mandatory** to avoid crashes on startup.
>
> macOS users: follow [these instructions](https://support.apple.com/guide/mac-help/open-a-mac-app-from-an-unknown-developer-mh40616/mac) to allow Ymir to run on your system. Ymir is signed with an ad-hoc certificate, flagging it as unverified.
>
> Linux users: if you choose to install the Flatpak version, make sure to [grant Ymir permission to access the filesystem](https://github.com/ymir-emu/Ymir/blob/main/TROUBLESHOOTING.md#game-discs-dont-load-with-the-flatpak-release) or your disc images won't load properly.
