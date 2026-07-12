## 1. Install Fedora Prerequisites

Open your terminal and use `dnf` to install the system dependencies required by ESP-IDF:

```bash
sudo dnf install gcc git wget make flex bison gperf python3 python3-pip cmake ninja-build ccache dfu-util libusbx

```

## 2. Install ESP-IDF

You will download the framework and install the specific compiler for your ESP32-C3.

1. **Clone the Framework:**
Create a directory for the framework and clone it from GitHub:

```bash
mkdir -p ~/esp
cd ~/esp
git clone --recursive https://github.com/espressif/esp-idf.git

```


2. **Run the Installer Script:**
Install the toolchain. Specifying `esp32c3` prevents it from downloading gigabytes of compilers for chips you don't own:

```bash
cd ~/esp/esp-idf
./install.sh esp32c3

```


3. **Activate the Environment:** Required whenever you want to use `idf.py`.
You must source this script in any terminal session where you plan to compile code:

```bash
. ~/esp/esp-idf/export.sh

```

*(Tip: Many Linux users create an alias in their `~/.bashrc` or `~/.zshrc` like `alias get_idf='. $HOME/esp/esp-idf/export.sh'` so they can just type `get_idf` to activate it.)*


---

## 3. Configure LazyVim for ESP-IDF (LSP Setup)

LazyVim uses `clangd` for C/C++ autocompletion and error checking. `clangd` needs a `compile_commands.json` file to understand how your project is built and where the ESP-IDF source files live.

Here is how to make LazyVim play nicely with your ESP32 project:

1. **Ensure `clangd` is installed in LazyVim:**
Open Neovim, type `:Mason`, find `clangd`, and press `i` to install it if it isn't already installed.
2. **Generate the build files:**
Navigate to your `esp32c3_blink` project directory in your terminal (make sure your ESP-IDF environment is active) and run:
```bash
idf.py reconfigure

```


This generates the build system without fully compiling the code. Crucially, it creates `build/compile_commands.json`.
3. **Symlink the commands file to your project root:**
`clangd` looks for `compile_commands.json` in the root of your project, not inside the `build/` directory. Run this in your project root:
```bash
ln -s build/compile_commands.json .

```

Now, when you open `main.c` in LazyVim, `clangd` will parse the symlinked JSON file, find all the ESP-IDF headers, and give you full intellisense, autocompletion, and "jump to definition" capabilities for all ESP-IDF functions.

---

## 4. Running a Program on the ESP32-C3

#### How to Build and Flash

Ensure your ESP-IDF environment is configured correctly, then run the following commands from the root of any specific module directory:

1. **Set Target Microcontroller:**
   ```bash
   idf.py set-target esp32
   ```

2. **Configure (Optional):**
   ```bash
   idf.py menuconfig
   ```

3. **Build, Flash, and Monitor:**
   ```bash
   idf.py build flash monitor
   ```

#### Grant Serial Port Access (Optional``)

> If you are using Fedora and run into "Permission denied" or "Port is busy" errors when trying to flash the ESP32-C3, it is usually a group permission issue.

Add your user to the `dialout` group to allow read/write access to USB serial devices:
```bash
sudo usermod -aG dialout $USER

```

- Verify Group Permissions

Check if the group addition applied to your current session by running:

```bash
groups

```

*(You can also use the `id` command).*

If you **do not** see `dialout` in the output, the permission change hasn't taken effect. **Reboot your PC** (or completely log out and log back in) to force the OS to apply the new group system-wide.

> **Fedora Specific Note:** If the port still shows as "busy" after a reboot, Fedora's `ModemManager` service might be hijacking the USB connection. You can temporarily stop it with `sudo systemctl stop ModemManager`.

#### Exiting the Serial Monitor

When you run `idf.py monitor`, the terminal will lock into the output stream. `Ctrl+C` will not work. To safely quit the monitor and return to your command line, press:

```text
Ctrl + ]

```

#### Wiping the ESP32-C3 (Erase Flash)

To completely stop the current program, format the memory, and wipe the ESP32-C3 back to a blank state, run the erase command:

```bash
idf.py erase-flash

```

*(Note: If your board mounts to a different port, replace `/dev/ttyACM0` with your actual port).*
