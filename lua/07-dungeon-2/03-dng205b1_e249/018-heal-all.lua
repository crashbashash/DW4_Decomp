-- matc01.lua
-- Runs the healing place whenever a player enters or leaves its area: whoever steps on gets HP and MP filled.
-- Stepping on also ends the state in which a player's attacks get slower and slower (CLEARMETAL); stepping off puts
-- that state on him again (SETMETAL).

-- "ALL" fills both HP and MP; g_dallhealeffect, copy 0, is the model that is switched on while somebody stands here.
funcHealGate("ALL", "g_dallhealeffect", 0)
local local_0
for playerIndex = 0, 3 do
    if be:MATisRidePlayer(playerIndex) == 1 then
        -- Just stepped on: his attacks have their normal speed again.
        be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "CLEARMETAL")
    end
    if be:MATisRideOffPlayer(playerIndex) == 1 then
        -- Just stepped off: from now on his attacks get slower, by four frames at a time.
        be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SETMETAL")
    end
end
