-- matt14.lua, matt15.lua
-- Turns the conveyor movement off for each player who enters the area, so that the floor no longer carries them
-- along.
local local_0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 and be:MATgetPlayerMatStat(playerIndex) == 2 then
        be:sd("PLAYER", nil, playerIndex, "SETCONVEYOR", "I<0>")
    end
end
