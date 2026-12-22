-- matc03.lua
-- Runs the second healing place of the stage (heal effect 1), which restores everything, when a player enters or
-- leaves it. Whoever steps on it is sent CLEARMETAL, and whoever steps off is sent SETMETAL.
funcHealGate("ALL", "g_dallhealeffect", 1)
local local_0
for playerIndex = 0, 3 do
    if be:MATisRidePlayer(playerIndex) == 1 then
        be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "CLEARMETAL")
    end
    if be:MATisRideOffPlayer(playerIndex) == 1 then
        be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SETMETAL")
    end
end
