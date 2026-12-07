# Elden Ring gameplay mods

[中文介绍](README.zh-CN.md)

Sellian Retaliation and Waterfowl Dance are two of my favorite projects. I designed them around decisions a player makes in the middle of a fight. I played each build, described where the controls or effects broke down, and worked with Codex on the next revision. Both videos come from my own gameplay.

## Sellian Retaliation

[![A dark vortex hangs in a stone hallway during the Sellian Retaliation playtest](sellian.webp)](https://youtu.be/0RWB0sX78Qo)

I gave Eternal Darkness a counterattack. When the vortex absorbs a fifth projectile, it sends a separate visible comet toward each exposed enemy within 50 metres. I tested a wall that completely hid an enemy and cover that left part of an enemy exposed. A comet could still reach the exposed part.

Two later changes came from playing against sustained volleys. I wanted two, three or four absorbed shots to count even if a fifth never arrived, so the nine-second timeout now returns a single comet at the corresponding strength. Then I noticed the next incoming shot could hit me the instant the counter fired. The final local build, v19, kept the four-metre absorption area active for another half-second. That brief window can catch the next shot without charging a second counter. I confirmed the timing in play.

The ten-second clip accompanies the original release. The half-second change came later. [Watch the release footage](https://youtu.be/0RWB0sX78Qo) · [Original Nexus Mods release](https://www.nexusmods.com/eldenring/mods/11500)

## Waterfowl Dance

[![The player crossing a snowy ledge in a flurry of sword arcs](waterfowl.webp)](https://youtu.be/02CXeJmynAI)

An early version stayed airborne beautifully and kept slashing above a nearby enemy's head. Fixing that made the move feel short and heavy when I used it to travel. Both experiences mattered, so I used the existing target lock to choose between them.

| What I do | What the skill does |
| --- | --- |
| Lock on near an enemy | Dive into striking range. During a lunge the direction updates as the target moves, including up or down a slope. |
| Lock on from farther away | Close the gap and keep pursuing during the flurry. |
| Leave the target unlocked | Leap, stay airborne between flurries and travel forward. I chose 24, 12 and 30 metres for the three stages. These are configured distances. |

Testing the two modes separately revealed that one build had loaded the new animations but still selected the combat branch when unlocked. Registering the missing mode switch restored the long flight. I then tested uphill and downhill tracking separately. The movement log recorded 689 adjusted steps submitted during that trial. [Watch the 34-second cut](https://youtu.be/02CXeJmynAI) · [Selected playtest data](playtest-evidence.json)

The original movement math and seven checks are available in a standalone C file. One test places the target uphill, one places it downhill and another stops the player just short of the target. The last check compares one step at 60 FPS with two shorter steps at 120 FPS. [Read the steering code and tests](waterfowl-steering.c)

```sh
cc -std=c11 waterfowl-steering.c -lm -o waterfowl-check
./waterfowl-check
```

## Three more designs I tested

| Project | Design and playtest |
| --- | --- |
| **Gate Ballista · 守城弩炮** | I turned Stormveil's fixed emplacement into equipment I could set up, aim, fire and dismantle by rolling away. Once the controls worked, merely aiming could drop the frame rate below 30. Testing while the ballista stood idle helped isolate the update loop. I confirmed frame rate, firing and dismantling recovered, then restored the fiery trail I had originally suspected. |
| **Scarlet Aeonia · 猩红艾奥尼亚** | The flower sometimes bloomed in midair when I cast from a ledge. Hitting the side of a tall enemy could also end the move before the bloom. I supplied both situations as tests and confirmed the revised descent reached the ground and completed the bloom. |
| **Light of Miquella · 米凯拉的光** | I wanted the scattered light to turn into roughly three seconds of aimed rain. Reconnecting the existing emitter kept the main blast intact. I checked that the follow-up hit, the knockdown still worked and a normal light attack was available afterwards. The data extract includes the exact field that changed. |

These are unofficial modifications of FromSoftware's game. The clips, design decisions and playtests above document my contributions to those existing spells, skills and assets.
