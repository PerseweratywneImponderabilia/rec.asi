# rec

ASI plugin for SA-MP 0.3.DL that adds a `/rec` command to reconnect to the current server.

## Usage

```
/rec [seconds]
```

Optional `seconds` delays the reconnect.

## Install

Put `rec.asi` in your GTA San Andreas folder (requires an ASI loader).

## Build

From an **x86** Visual Studio Developer Command Prompt (the game is 32-bit):

```
cl /O2 /LD rec.cpp user32.lib /Fe:rec.asi
```