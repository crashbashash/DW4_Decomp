-- matc03.lua
-- Runs when a player enters or leaves the second healing place of the stage (heal effect 1), which restores
-- everything. Whoever steps on it is also freed from the state in which attacks get slower and slower (CLEARMETAL);
-- whoever steps off is put into it (SETMETAL). Why leaving does so is not known.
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
