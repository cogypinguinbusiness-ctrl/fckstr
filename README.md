# fckstr

A lightweight command-line image editor written in pure C, featuring simple image effects and more to come.

## Updates

**fckstr beta is now at version 0.0.3!**

A new effect, **saturation**, has been added.

- to use it, simply type

```
-saturation <NUMBER_OF_CHOICE>
```

example 

```
-saturation 1
```


## download

To download Fckstr, it is as easy as downloading `fckstr.exe` from the main page.

To use it, you need to open a terminal in the folder where your `.exe` is located and paste this into your terminal:

```bash
.\fckstr.exe <path-to-image> <option>
```

For example:

```bash
.\fckstr.exe photo.png -gray
.\fckstr.exe photo.png -invert
.\fckstr.exe photo.png -threshold
```

If you want to use Fckstr without typing `.\` or navigating to its folder every time, you need to add the folder containing `fckstr.exe` to your Windows environment variables `PATH`.

## features

- `-gray` — Converts an image to grayscale.
- `-invert` — Inverts the image's colors.
- `-threshold` — Converts an image to black and white.
- `-negative` — applies negative effect onto the image.
- `-saturation <NUM_OF_CHOICE>` — Saturates the image.
- `--help` — Displays the help message.
- `--version` — Displays the current version.

## output

Edited images are saved as `fckstr.png` in the folder where you run the program.

**Note:** Running the same effect twice may overwrite an existing `fckstr.png`.

## third-party libraries

Fckstr uses the following libraries:

- [stb](https://github.com/nothings/stb) by Sean Barrett
  - `stb_image.h` — Used for loading images.
  - `stb_image_write.h` — Used for writing images.

Much thanks to Sean Barrett and everyone who contributed to these libraries!

## version

Fckstr — Beta 0.3

Made by cog.
