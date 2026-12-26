### Multiplayer
   * New multiplayer games have a match id, which is kept when they are saved and reloaded.
### Multiplayer server
   * The new `MATCH_ID` column of the `game_info` table identifies which games are reloads of the same match. It needs to be added to existing databases before updating wesnothd.
