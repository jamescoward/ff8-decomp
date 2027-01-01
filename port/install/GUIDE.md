# Installing ff8-3ds

ff8-3ds plays Final Fantasy VIII on a New Nintendo 3DS, from your own discs. This guide takes you from the discs to the game. Plan about
half an hour, most of it waiting for files to copy.

## What you need

- A **New** Nintendo 3DS, New 3DS XL or New 2DS XL. The older models (3DS, 3DS XL, 2DS) can't run it yet. If you aren't sure which you have: the
  New ones have the buttons ZL and ZR, and a small nub above A, B, X and Y.
- **Luma3DS** on it. If your console has no custom firmware, follow <https://3ds.hacks.guide> first.
- The four discs of the **American** version of Final Fantasy VIII, as image files on your computer: a `.bin` or `.img` of about 700 MB for each disc.
  An ordinary `.iso` doesn't work, since it has lost the movies. The European and Japanese versions don't work.
- **3 GB** free on the console's SD card, and a way to put the card into your computer.
- The file `install.html` that came with ff8-3ds.

ff8-3ds comes without the game: you need your own copy. Please don't ask for the discs or share yours. It is made by fans and isn't affiliated with Square
Enix, Sony or Nintendo.

## 1. Get the card ready

1. Switch the console off, take out its SD card, and put it into the computer.
2. Open `install.html` in **Chrome or Edge**. It works without the internet, and none of your files leave the computer.
3. Drop the four disc images on the page. It checks each one, and says what to do if something is wrong.
4. If the page asks how you want to start the game, choose the HOME Menu.
5. Press **Choose the SD card** and choose the card itself, not a folder on it. Allow the browser to save there.
6. Wait until the page says that the card is ready. This takes some minutes. Then eject the card.

**In Firefox or Safari** the page can't write to the card. It gives you a zip in place of step 5. Unzip it, copy the folders in it to the top of the
card, and copy the four disc images into `3ds/ff8` on the card. The page says so when one has to be renamed there.

## 2. Install it

Put the card back into the console and switch it on.

- **For the HOME Menu:** open FBI, choose `SD`, then `cias`, then `ff8-3ds.cia`, then `Install CIA`. ff8-3ds is then on the HOME Menu, like any
  other game.
- **For the Homebrew Launcher:** there is nothing to install. Open the Homebrew Launcher and choose ff8-3ds.

## 3. Turn on the sound

The game needs one small file from your own console for its sound. You make it once:

1. Press **L, Down and SELECT** together. Luma3DS's menu comes up.
2. Choose **Miscellaneous options**, then **Dump DSP firmware**.
3. Press B until the menu is gone.

If you forget, ff8-3ds reminds you when it starts, and plays without sound.

## Playing

| 3DS | In the game |
|---|---|
| Circle Pad | walk: push a little to walk slowly, further to run |
| A | confirm, talk |
| B | go back |
| X | the menu |
| Y | ask for a game of cards |
| L, R, ZL, ZR | L1, R1, L2, R2 |

The menus are on the lower screen and answer to the stylus. You never have to change discs: with
all four on the card, the game goes on by itself.

Saving works as in the original, on a memory card that is a file on your SD card. The game also saves by itself when you walk into a room: choose
Autosave on the title screen to go on from there.

NEW GAME asks whether you want the original or the enhanced game. Autosaves, widescreen, smoother battles and most of what ff8-3ds adds come with the enhanced one. You can change it
at any time: open Config in the menu and touch Extras.

## Updating

1. Get the new `install.html`.
2. Open it and choose **disc 1 only**. The other discs, and your saves, stay on the card as they are.
3. Go on from step 5 above. For the HOME Menu, install the new `ff8-3ds.cia` over the old one.

Always use the files of one version together. If ff8-3ds says that `psxrel.bin` is for another version, do these steps again.

### Over Wi-Fi, with the card left in the console

This is for an update, when the discs are on the card already. You need an FTP app on the console, such as FTPD, and one on your computer or phone. An iPhone's
Files app can't do FTP by itself.

1. Open the new `install.html`, choose **disc 1 only**, and press the button for the **zip**. Every browser has it, on a phone too, if disc 1 is on that phone.
2. Unzip it. On a phone, tap it in the Files app.
3. Start the FTP app on the console and leave the console open, on its charger. Type the address it shows into the FTP app on your computer or phone, which has to be on the
   same Wi-Fi. If you can choose a transfer mode, choose binary.
4. Copy the files over the old ones:

   | From the zip | To this folder on the console |
   |---|---|
   | everything in `3ds/ff8` | `/3ds/ff8` |
   | `ff8-3ds.cia`, in `cias` | `/cias` (make the folder if it isn't there) |

   Copy the files, not the folders: some FTP apps replace a whole folder, and your discs and saves are in `/3ds/ff8`.
5. **Compare the size of each file**, in bytes, with the one from the zip. FTP can cut a file short. If one differs, copy it again.
6. Close the FTP app, and install `ff8-3ds.cia` with FBI, as under "2. Install it". If you start ff8-3ds from the Homebrew Launcher, there is nothing to install.

## Your saves

They are in `3ds/ff8` on the SD card: `bu00` and `bu10` are the two memory cards, and `autosave` has the autosaves. Copy these three folders to your
computer now and then. Removing ff8-3ds from the HOME Menu doesn't delete them.

## When something is wrong

| What you see | What to do |
|---|---|
| "This console can't run the game yet" | It is one of the older models. There is nothing to fix. |
| "There is no disc of the game" | The images aren't in `3ds/ff8` on the card. Do step 1 again. |
| "psxrel.bin is for another version" | See "Updating". |
| "There will be no sound" | See step 3. |
| The page says that a disc isn't the usual copy | It may still work. If the game stops in the same place every time, make a new image of that disc. |
| The game stops with text on the lower screen | Take a photo of it. Press START to leave. The file `3ds/ff8/ff8.log` says what happened: send it with your report. |

## To remove it

Delete the folder `3ds/ff8` from the card. That deletes your saves too, so copy them first if you want to keep them. For the HOME Menu, also delete the
title in System Settings, under Data Management.

## Credits and licences

ff8-3ds is free software, and other people's work is in it. Whose, their licences, and where the source is: open "Credits and licences" at the foot of
`install.html`, read `3ds/ff8/notices.txt` on the card, or hold **SELECT** while ff8-3ds starts.
