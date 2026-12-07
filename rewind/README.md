# Rewinding a stealth encounter

What if I could see a mistake happen in reverse, pick a point before it happened, then walk a different way? I wanted the feel of a racing game's rewind in a hotel encounter in *007 First Light*.

![A player walks towards a hotel employee, rewinds down the corridor and turns away](hotel-preview.webp)

[Watch or download the 12-second recording](hotel-rewind.mp4)

### What changed after playing it

The recording shows the first five-second prototype. The player approached the hotel employee, watched the character and camera retrace their path, and moved in a new direction after regaining control. The recorded position change in that run was 6.66 metres.

Five seconds felt too short, and the original picture looked soft. I asked for a full-resolution preview, repeatable five-second steps and a choice to resume from the selected point or cancel the preview. The later version ran at a recorded 3840 × 2160 in the hotel and supported six steps by default. Its picture history had a 1 GiB memory budget. The short video above is from the earlier build.

### Did the guard remember?

I prioritised enemy awareness over mission triggers. To check this, a test build set one real NPC's recognition and combat target in a scene with 31 active NPCs. Rewinding to before recognition cleared the game's identified and fighting indicators. In a second trial, rewinding into the recognition period restored them. These were controlled single-guard tests. Group pursuit, mission alarms and revival were outside that test.

The mod uses the community [ZKntSDK](https://github.com/OrfeasZ/ZKntSDK). The [picture clock](PictureClock.hpp) is an excerpt from my local C++ prototype. Its scene and branch counters let the capture worker discard late updates after a scene change or a committed rewind. The game and its visual assets belong to their respective owners.
