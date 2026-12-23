-- matc01.lua
-- Runs the healing place that restores everything, when a player enters or leaves its area. It also ends the slowing
-- of attacks (CLEARMETAL) for a player who steps on, and sets it (SETMETAL) for one who steps off: his attacks then
-- get slower and slower.

-- ALL is the kind of healing, g_dallhealeffect the model of the glow. The 0 is probably the number of its copy.
funcHealGate("ALL", "g_dallhealeffect", 0)
local local_0
for playerIndex = 0, 3 do
    if be:MATisRidePlayer(playerIndex) == 1 then
        -- Has just stepped on: his attacks have their normal speed again.
        be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "CLEARMETAL")
    end
    if be:MATisRideOffPlayer(playerIndex) == 1 then
        -- Has just stepped off: his attacks get slower, by four frames at a time. Why this place does so is not
        -- known.
        be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SETMETAL")
    end
end
