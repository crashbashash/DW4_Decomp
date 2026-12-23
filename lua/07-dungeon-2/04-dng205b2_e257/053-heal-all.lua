-- matc02.lua
-- Works the stage's healing place: runs when a player enters or leaves its area and hands the healing to the helper
-- funcHealGate. It also ends the slowing of a player's attacks (CLEARMETAL) when he steps on, and starts it
-- (SETMETAL) when he steps off; why it does so is not known.

-- The model named is the light effect of the healing place. 'ALL' is the kind of healing; the helper is in func.lua.
-- What the 0 stands for is not known.
funcHealGate("ALL", "g_dallhealeffect", 0)
local local_0
for playerIndex = 0, 3 do
    if be:MATisRidePlayer(playerIndex) == 1 then
        -- His attacks have their usual speed again.
        be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "CLEARMETAL")
    end
    if be:MATisRideOffPlayer(playerIndex) == 1 then
        -- From now on his attacks get slower and slower, by four frames at a time, until a CLEARMETAL ends it, as
        -- stepping on here does.
        be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SETMETAL")
    end
end
