```
 ███████╗ ██████╗██╗  ██╗███████╗████████╗██████╗
 ██╔════╝██╔════╝██║ ██╔╝██╔════╝╚══██╔══╝██╔══██╗
 █████╗  ██║     █████╔╝ ███████╗   ██║   ██████╔╝
 ██╔══╝  ██║     ██╔═██╗ ╚════██║   ██║   ██╔══██╗
 ██║     ╚██████╗██║  ██╗███████║   ██║   ██║  ██║
 ╚═╝      ╚═════╝╚═╝  ╚═╝╚══════╝   ╚═╝   ╚═╝  ╚═╝
```

A lightweight command-line image editor written in C with a bit of Python, featuring simple image effects and more to come. (Microsoft's language model somehow believes that roughly 80% of the code was written in Python, which is pure bullshit.)

## Updates

**fckstr has just gotten a _major_ update!**

fckstr is now able to convert images into `ASCII art`.
This is possible due to the `ascii_magic` library

- to use it, simply type

```
fckstr <your-image> -ascii
```

example

```
fckstr -test.jpg -ascii
```

## Download

To download Fckstr, clone the repository:

```bash
git clone https://github.com/cogypinguinbusiness-ctrl/fckstr.git
```

Then, navigate into the `fckster` directory. You can run the program using the following command (make sure your image is in the same directory):

```bash
.\fckstr.exe <path_image> <option>
```

For example:

```bash
.\fckstr.exe photo.png -gray
.\fckstr.exe photo.png -invert
.\fckstr.exe photo.png -threshold
```

**However, it is highly recommended that you add `fckstr.exe` to your system's PATH** so you can run it from any directory.

## features

- `-gray` — Converts an image to grayscale.
- `-invert` — Inverts the image's colors.
- `-threshold` — Converts an image to black and white.
- `-negative` — applies negative effect onto the image.
- `-saturation <NUM_OF_CHOICE>` — Saturates the image.
- `-ascii` — converts image into ascii art.
- `--help` — Displays the help message.
- `--version` — Displays the current version.

## output

Edited images are saved as `fckstr_<effectname>.png` in the folder where you run the program.

**Note:** Running the same effect twice will overwrite an existing `fckstr_<effectname>.png`.

## Contributing

Contributions are welcome! If you'd like to help improve Fckstr, feel free to contribute.

You can contribute by:

- Reporting bugs or issues.
- Suggesting new features or improvements.
- Fixing bugs.
- Improving documentation.
- Adding new image-processing effects.

### How to contribute

**Note:** The use of AI tools is allowed to a certain extent. However, you must not rely on AI to do 100% of the work. Your contributions should reflect your own effort, understanding, and involvement.

1. Fork this repository.
2. Clone your fork:
   ```bash
   git clone https://github.com/YOUR-USERNAME/fckstr.git
   ```
3. Create a new branch for your changes:
   ```bash
   git checkout -b feature/your-feature
   ```
4. Make your changes and test them.
5. Commit your changes:
   ```bash
   git add .
   git commit -m "Add: your feature"
   ```
6. Push your branch:
   ```bash
   git push origin feature/your-feature
   ```
7. Open a Pull Request on GitHub.

Thank you for helping make Fckstr better!

## third-party libraries

Fckstr uses the following libraries:

- [stb](https://github.com/nothings/stb) by Sean Barrett
  - `stb_image.h` — Used for loading images.
  - `stb_image_write.h` — Used for writing images.

- [ascii_magic](https://github.com/LeandroBarone/python-ascii_magic) by Leandro Barone

Much thanks to everyone who made/contributed to these projects

## version

Fckstr — Beta 0.4

Made by k3iz3r.
