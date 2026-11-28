# Smarter Guard Dogs & Sentries for HellForge

**Helldivers 2 · HellForge compatibility kit · 5.2.0-hf5**

Guard Dogs and sentries spend less time firing at corpses, cover and armor they cannot penetrate. They also check who is in the firing line, where a turning turret will sweep, and who is close to an explosive target. This HellForge port restores those checks when the game’s player records move and gives sentries an earlier opportunity to stop when you run across their fire.

The original targeting and friendly-fire logic is by **Th3chef**. This repository contains the HellForge changes and a small offline builder. You supply the [original 5.2.0 release](https://github.com/Th3chef/Smarter-Guard-Dogs-and-Sentries/releases/tag/v5.2.0).

## Build and install

1. Download this repository from **Code → Download ZIP** and extract it. Keep `changes/`, `port.json` and `build_port.py` together.
2. Download the regular player asset **`Smarter-Guard-Dogs-and-Sentries-5.2.0.zip`** from the [original release](https://github.com/Th3chef/Smarter-Guard-Dogs-and-Sentries/releases/tag/v5.2.0). Leave that ZIP intact and put it beside `build_port.py`.
3. In that folder, run the command below with Python 3.8 or newer. On Windows, you can use `py -3` in place of `python`.

   ```sh
   python build_port.py Smarter-Guard-Dogs-and-Sentries-5.2.0.zip
   ```

4. Close the game. In **HellForge → Mods → Add mods…**, add the generated **`Smarter-Guard-Dogs-and-Sentries-5.2.0-hf5.zip`**. When updating an existing copy, accept HellForge’s replacement prompt. Enable the mod and [Bingus Shared Loader](https://github.com/CowboyBingus/BingusSharedLoader/releases), then start the game through HellForge. For the loader, upstream recommends **v19 or newer**.
5. Keep the core, **Guard Dogs** and **Sentries** enabled. Under **Intelligence**, choose **Armor Intelligence and Target Prioritization**. Under **Safety**, choose **You and your teammates** to protect the squad from your own equipment. **SEAF Safety** and **Sentry Safety** extend protection to NPC allies and friendly emplacements, respectively.

The builder checks the input version and every output member. It writes a new ZIP in the current directory and leaves the original intact. Use `-o path/to/new.zip` to choose another output name.

## How the mod improves kill efficiency

The add-on filters the game AI’s candidate targets and requests a new target when the current one becomes unsuitable. Weapon damage and rate of fire stay at their game values.

| In a mission | What changes |
| --- | --- |
| A target dies or moves behind a ridge | The gun can switch targets. Gun sentries also account for terrain they have observed and can drop an enemy after sustained fire fails to reduce its health. |
| A Machine Gun Sentry is facing a Hulk | Armor Intelligence considers the part presented to the weapon. A visible rear heatsink is a viable shot. An armored front can make another enemy the better choice. |
| Enemies crowd a position | Guard Dogs favor threats close to their owner. Sentries defend themselves first, then apply weapon-specific priorities. Rocket and Autocannon sentries favor heavier targets, while Machine Gun and Gatling sentries favor lighter ones. |
| The Rover has set an enemy on fire | It can move its beam to a nearby unlit enemy while the first keeps burning. |

## How the mod reduces teamkills

- **Direct fire and turret rotation.** A protected character in the firing line can cause a hold or a target change. Weapons such as the Gatling Sentry also check the arc they sweep while turning. A clear line to the next enemy alone would miss a teammate standing between the two aim directions.
- **A player running across a sentry.** With local-player safety enabled, the port adds **0.35 m** of clearance around the on-foot player. During ordinary movement it uses recent velocity to check a second position **0.4 seconds ahead**. This lets a sentry react before the player reaches its firing line.
- **Splash and chain damage.** Mortars and explosive sentries check the area near an intended impact. The Tesla Tower also skips enemies within **10 m** of a protected Helldiver because the arc can chain from the enemy to the player.
- **Limits in co-op.** These checks control equipment owned by the local player. A shell in flight or a Tesla discharge already underway can still hit someone who moves into its path.

## Changes specific to HellForge

| Change in the port | Why it matters |
| --- | --- |
| Check the active player slots and use fallback lookups when the slot points to an entity owned elsewhere | The Guard Dog and personal safety checks can find their owner even when the local Helldiver is outside slot zero. |
| On the supported game build, follow the relocated entity table | Mods such as HellForge Difficulty can move that table. With a stale location, the add-on could detect a placed sentry yet fail to find the player standing in front of it. |
| Add the local-player crossing check | The on-foot player gets both a clearance margin and a short movement prediction during sentry safety checks. |
| Use 70% as the default translucent marker opacity | Target icons obscure less of the enemy. The solid *Behind walls* display mode retains its own rendering. |

The Lua additions are in [changes/](changes/). [port.json](port.json) maps them to the original 5.2.0 package. Its two SHA-256 fingerprints cover the sorted member names and their contents, so ZIP timestamps and compression settings can vary. The original mod and artwork remain subject to [Th3chef’s terms](https://github.com/Th3chef/Smarter-Guard-Dogs-and-Sentries/blob/v5.2.0/LICENSE).

## 中文简介

**杀敌效率。** 守卫犬优先处理靠近主人的敌人。机枪哨戒会判断当前角度能否打穿装甲，例如浩克露出背部散热器时可以开火。目标已死、躲进掩体或持续射击也打不掉血时，武器可以转火。激光犬则能在点燃一只敌人后，把光束移向下一只。这些机制来自 Th3chef 的原版。

**防止 TK。** 开火前检查友军是否挡住射线，炮塔转向时还会检查枪口扫过的区域。迫击炮和爆炸武器会避开贴近友军的落点，特斯拉塔会跳过可能把电弧传给玩家的敌人。HellForge 移植版给步行中的本地玩家额外留出 **0.35 米**，并检查约 **0.4 秒后**的预计位置，让哨戒有机会在你跑进火线之前停火。已出膛的炮弹仍可能误伤。

**hf5 改了什么。** 某些 HellForge 模组会移动实体表，导致哨戒能识别敌人，却找不到需要保护的玩家。hf5 会跟随移动后的实体表，并通过多个玩家槽位和备用查询找到本地玩家。使用时先下载原版 5.2.0，再运行上面的命令生成安装包。
