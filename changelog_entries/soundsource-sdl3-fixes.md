### Lua API
   * Fixed changing the sounds or locations of a source in wesnoth.audio.sources adding a nameless copy instead of updating the source.
   * Fixed assigning an existing sound source to another id in wesnoth.audio.sources ignoring the new id.
   * Fixed changes to the delay, chance, loop, range, fade_range, check_fogged and check_shrouded of a source in wesnoth.audio.sources being ignored.
   * Fixed wesnoth.audio.volume and wesnoth.audio.music_list.volume returning an invalid number when the matching volume preference is 0%.
### Miscellaneous and Bug Fixes
   * Fixed several audio regressions from the SDL3 migration:
      * Fixed [sound_source] volume not fading correctly with distance (issue #11395).
      * Fixed all sounds except music being mixed down to mono and played too quietly.
      * Fixed the dawn and dusk sounds not playing.
      * Fixed story voices overlapping when moving to the next or previous page.
      * Fixed the log not saying why a sound or music file failed to load.
      * Fixed memory use growing with every song played, up to 30 whole music files. Only the current song is kept now.
   * Fixed a looping [sound_source] jumping abruptly to full volume when scrolled into range instead of fading in (issue #11395).
   * Sound sources now update their volume when zooming while the view is against a map edge.
   * [sound_source] volume now fades smoothly while scrolling instead of in whole-hex steps.
   * [sound_source] chance is now rolled once per second, as documented, instead of every frame. Sounds with a chance below 100 will play less often.
   * Fixed sound sources from later turns still playing after resetting a replay or using Replay Turn.
   * Fixed story voices still playing after the story is skipped or closed (issue #3832).
   * Fixed story voices stopping abruptly when interrupted. They now fade out over half a second.
   * Fixed a possible crash on music files with an empty title tag.
   * Fixed the version report listing the wrong number of audio drivers.
   * The dawn and dusk sounds now only play when the turn changes, not at the start of a scenario or when loading a save.
