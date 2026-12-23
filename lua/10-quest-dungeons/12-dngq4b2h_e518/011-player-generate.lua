-- matt10.lua, matt11.lua, matt12.lua
-- Runs when a player enters or leaves one of three areas; it always turns the quicksand off. When somebody has just
-- entered, everybody who has fallen comes back at the place of the lowest-numbered player among those entering, with
-- 1 HP and the MP they had before.

-- Stage helper; matt07 to matt09, the areas of the quicksand itself, turn it on. Here it goes off on entering and on
-- leaving.
stageLocalFuncQuickSandOff()
if be:MATisPlayer() == 1 then
    -- Brings one fallen player back at the place arg_1, after delay frames.
    local generatePlayer = function(playerIndex, arg_1, delay)
    -- Missing MP as a negative number. The game fills HP and MP of a player with 0 HP first; this takes the surplus
    -- MP away again.
    local local_3 = (be:SYSctlPlayer("MP", "GETMMP", playerIndex, 0) - be:SYSctlPlayer("MP", "GETMP", playerIndex, 0)) * -1
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "GENERATE", arg_1, delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_HIDE", delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_ENTR", delay + 1)
    -- Values: player, amount, show the healing effect, set exactly. The last 1 sets the HP, which leaves the player
    -- with 1.
    be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<0>/I<0>/I<1>", delay + 2)
    be:sd("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. local_3 .. ">", delay + 2)
end
    local local_1
    local ramNo
    local local_3
    -- local_1 becomes 1 when somebody has just entered; ramNo becomes the lowest number among those players.
    local_1 = 0
    ramNo = 3
    for playerIndex = 0, 3 do
        if be:MATisRidePlayer(playerIndex) == 1 then
            local_1 = 1
            if ramNo > playerIndex then
                ramNo = playerIndex
            end
        end
    end
    if local_1 == 1 then
        local posStr
        posStr = be:PLAYERgetPosStr(ramNo, 0, 0, 0)
        -- g_fall0 to g_fall3 are 1 for a player who fell into the pit (set by matt13.lua) and has not come back yet.
        if g_fall0 == 1 then
            generatePlayer(0, posStr, 0)
            g_fall0 = 0
        end
        if g_fall1 == 1 then
            generatePlayer(1, posStr, 0)
            g_fall1 = 0
        end
        if g_fall2 == 1 then
            generatePlayer(2, posStr, 0)
            g_fall2 = 0
        end
        if g_fall3 == 1 then
            generatePlayer(3, posStr, 0)
            g_fall3 = 0
        end
        -- Same number as in g_posTbl61, the table of return places in matt13.lua. That script uses the table
        -- directly, not this variable.
        g_fallPos = 61
    end
end
