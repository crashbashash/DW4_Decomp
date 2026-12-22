-- matt13.lua
-- Turns the conveyor movement on for each player who enters the area, so that the floor carries them along in one
-- fixed direction.
local local_0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 and be:MATgetPlayerMatStat(playerIndex) == 2 then
        be:sd("PLAYER", nil, playerIndex, "SETCONVEYOR", "V<0.3,0.0,0.0>/I<1>")
    end
end
