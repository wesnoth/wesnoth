### Lua API
   * Added `wesnoth.get_player_gender()` and `stringx.format_player_gender()` to format messages according to the player's grammatical gender preference (issue #11869).

### Translations
   * Added support for `player_male^` and `player_female^` Gettext contexts on player-addressed strings, automatically falling back to the standard translation when a language does not provide a separate gendered form (issue #11869).

### User interface
   * Added an optional "Address me as" preference (`Not specified` / `Male` / `Female`) in the General Preferences and Language Selection dialogs (issue #11869).

### WML Engine
   * Added `player_male_message=`, `player_female_message=`, `player_male_voice=`, and `player_female_voice=` to `[message]`, `player_male_label=`, `player_female_label=`, `player_male_description=`, and `player_female_description=` to `[message][option]`, and `player_male_story=` and `player_female_story=` to `[story][part]` (issue #11869).
