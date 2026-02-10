# t6-server-wine-ntwait-chill
A simple but effective optimization for Plutonium BO2 servers that reduces idle CPU usage by reducing NtWait calls.

This repository provides a small `loader.exe` and `hook.dll` used to
launch Plutonium without directly starting the Plutonium bootstrapper
via Wine.

------------------------------------------------------------------------

## Installation / Usage

1.  **Download** `loader.exe` and `hook.dll` from the **[latest GitHub Release](https://github.com/kabel2/t6-server-wine-ntwait-chill/releases/latest)**.

2.  **Copy both files** into:

    `Plutonium/bin/`

    (the same folder where the bootstrapper is located)

    The bootstrapper **must** be named exactly:

    `plutonium-bootstrapper-win32.exe`

3.  **Instead of starting**:

    ``` bash
    wine bin/plutonium-bootstrapper-win32.exe
    ```

    Start:

    ``` bash
    wine bin/loader.exe
    ```

------------------------------------------------------------------------

## Optional: Delay Control via NTWAIT_MS

You can control the delay via the environment variable `NTWAIT_MS`.

-   Default value: `15` (milliseconds)

Example with custom delay:

``` bash
NTWAIT_MS=25 wine bin/loader.exe $GAME_MODE $GAME_PATH -dedicated ...
```

------------------------------------------------------------------------

## Building from Source (C/C++)

To build the binaries yourself, you need **MinGW32** installed.

Download MinGW32: https://gnutoolchains.com/mingw32/

### Build hook.dll

``` bash
i686-w64-mingw32-gcc -shared hook.c -Iminhook/include   minhook/src/buffer.c   minhook/src/hook.c   minhook/src/trampoline.c   minhook/src/hde/hde32.c   -o hook.dll
```

### Build loader.exe

``` bash
i686-w64-mingw32-gcc loader.c -o loader.exe
```

------------------------------------------------------------------------

## Notes

-   Place `hook.dll` and `loader.exe` inside `Plutonium/bin/`.
-   Ensure the bootstrapper filename is **exactly**
    `plutonium-bootstrapper-win32.exe`, otherwise it will not work.
