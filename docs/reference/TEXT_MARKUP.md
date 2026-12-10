# Game text markup

Subtitle text can hold tokens between tildes, such as `~n~` or `~INPUT_PHONE~`. The game turns them into
line breaks, colours, button icons and other icons. Text that a mod shows with `shvi::hud_help_show` or
`shvi::hud_subtitle_show` goes through the same code, so a mod can use the same tokens.

The full token lists are in [TEXT_MARKUP_TOKENS.md](TEXT_MARKUP_TOKENS.md).

## Syntax

```
~TOKEN~
~TOKEN|Modifier~
~TOKEN|Modifier,Modifier=Value~
```

- A token starts and ends with `~`.
- Modifiers follow a `|`. A comma separates two modifiers.
- Token names are upper case, except the short codes below.

## Layout and style

| Token | What it does | Game text |
|---|---|---|
| `~n~` | New line | `Aim~n~~INPUTGROUP_LOOK~` |
| `~s~` | Back to the normal style. It ends a highlight or a colour | `Go to the ~o~tee~s~` |
| `~o~` | Highlight for the thing an objective is about | `Enter the ~o~lab~s~` |
| `~e~` | Highlight for enemies and targets | `Shoot the ~e~targets~s~` |
| `~c~` | Highlight for a companion | `Leave space for ~c~Jason~s~ to play` |
| `~b~` ... `~b~` | Emphasis. A second `~b~` ends it, not `~s~` | `~b~Tip:~b~ Hold ~INPUT_REVEAL_HUD~` |
| `~d~` ... `~d~` | Wraps whole spoken lines. Meaning not known | `~d~If you don't get off, I'm telling the law.~d~` |
| `~COLOR_NAME~` | A named colour, until `~s~` | `Get in your ~COLOR_PERSONAL~car~s~` |
| `~case_lower~` ... `~case_end~` | Keeps the part in lower case where the UI shows text in upper case | `1990~case_lower~s~case_end~ Military` |

## Button icons

| Token | What it is |
|---|---|
| `~INPUT_NAME~` | The icon for one control, for example `~INPUT_PHONE~` |
| `~INPUT_39~` | The same, with the control's index in place of its name |
| `~INPUTGROUP_NAME~` | The icon for a group of controls, such as a stick: `~INPUTGROUP_MOVE~` |
| `~ACTION_NAME~` | The icon for an action: `~ACTION_INTERACT~` |

The text names a control, not a button. The game draws the icon for it.

### Modifiers

| Modifier | What it does | Game text |
|---|---|---|
| `UrgentPulse` | The icon pulses to draw the eye | `Close the map ~INPUT_MAP\|UrgentPulse~` |
| `Gutter` | Draws the hold ring around the icon. This is a reading of the name, not checked | `Hold ~INPUT_SHOW_SWITCH_CHARACTER\|Gutter~ to access partner actions.` |
| `PromptId=CTX_NAME` | Ties the icon to one of the game's own prompts. The game's text uses it in minigames | `Hold ~INPUT_AIM\|PromptId=CTX_PROLO_AIM~ to aim` |
| `PromptStyle=N` | Picks a prompt style. `1` and `2` are used. Meaning not known | `~INPUT_SHOW_SWITCH_CHARACTER\|PromptStyle=1~` |

Combined: `~INPUT_AIM|PromptId=CTX_AIM,Gutter,UrgentPulse~`.

`PromptId` values in the game's text: `CTX_AIM`, `CTX_BACK`, `CTX_CHARGE`, `CTX_CONTROL`, `CTX_GRIP`,
`CTX_HOOK`, `CTX_PROLO_AIM`, `CTX_PROLO_THREAT`, `CTX_SWING`. A mod has no prompt of its own to point at,
so leave `PromptId` out.

## Icons

`~BLIP_NAME~` draws an icon in the text. The names cover map blips, phone apps, stores, emoji and more.

| Form | What it does | Game text |
|---|---|---|
| `~BLIP_NAME~` | The icon | `Select Contacts ~BLIP_APP_CONTACTS~` |
| `~BLIP_NAME\|COLOR_NAME~` | The icon in a named colour | `~BLIP_CASH_BAG\|COLOR_PERSONAL~ Stow Stash Bag` |
| `~BLIP_NAME\|MODIFIER_OVERLAY_STORE_OFFER~` | The icon with an overlay | `~BLIP_STYLE_STORE_CAR_OFFRD\|MODIFIER_OVERLAY_STORE_OFFER~` |

## Values the game fills in

The game replaces these with values it passes along with the text. A mod's plain string has no values, so
they are of no use there. They are listed so you can read game text.

| Token | What it is |
|---|---|
| `~1~` to `~8~` | Value number 1 to 8 |
| `~1$~` | The value as money |
| `~1b~` | The value as an icon |
| `~1m~` | The value as a distance or a height: `Distance: ~1m~ / Height: ~2m~` |
| `~1T~` | The value as a time of day: `The next bus is estimated to arrive at ~1T~.` |
| `~1w~` | Another value format. Meaning not known |

## Subtitle tokens

Speech subtitles have their own tokens. They time the text to the audio. Do not use them in mod text.

| Token | What it is | Game text |
|---|---|---|
| `~sl:0.47:1.49~` | Starts a subtitle part. The numbers look like a delay and a length in seconds. The second number can be left out | `~sl:0:2.67~Apparently he put someone in a coma this time.` |
| `~lr:0.32:2.49~` | Like `~sl~`. Rare. Meaning not known | |
| `~tone~` ... `~tone~` | Wraps a sound that is not speech | `~tone~ [laughs] ~tone~` |
| `~t~` | Starts a translated line | `~t~In Spanish: She'll be back.` |
| `~m~` | Starts the second speaker's line, after `~n~` | `~t~Can I?~n~~m~In Spanish: Of course, girl.` |
| `~rp~` | Sits in the middle of a line. Meaning not known | `Alright, ~rp~so maybe Raina and I do get a little friendly.` |

## Examples

A help box with a pulsing button icon and a second line:

```cpp
std::uint64_t id = 0;
shvi::hud_help_show("Press ~INPUT_PHONE|UrgentPulse~ to use your phone~n~Select Contacts ~BLIP_APP_CONTACTS~",
                    7500, &id);
```

An objective line with a highlight:

```cpp
shvi::hud_subtitle_show("Go to the ~o~garage~s~", 5000);
```

A named colour and a coloured icon:

```cpp
shvi::hud_subtitle_show("Get in your ~COLOR_PERSONAL~car~s~ ~BLIP_STYLE_PERSONAL_VEHICLE|COLOR_PERSONAL~", 5000);
```

Only the first form (`~n~` and an `~INPUT_...~` icon in the help box) was tried from a plugin. The text
limit is 511 bytes, tokens included. See [SDK.md](../SDK.md#game-hud-text-abi-18).
