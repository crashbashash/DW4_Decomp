-- matc01.lua
-- Runs the healing place that restores everything for players who step on its area. It also sends CLEARMETAL to a
-- player who steps on and SETMETAL to one who steps off.
funcHealGate("ALL", "g_dallhealeffect", 0)
local local_0
for playerIndex = 0, 3 do
    if be:MATisRidePlayer(playerIndex) == 1 then
        be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "CLEARMETAL")
    end
    if be:MATisRideOffPlayer(playerIndex) == 1 then
        be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SETMETAL")
    end
end
