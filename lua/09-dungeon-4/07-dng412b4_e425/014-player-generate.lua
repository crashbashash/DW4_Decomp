-- matt18.lua
-- When a player reaches this safe ground, brings teammates who fell into a pit back beside him with 1 HP and their
-- former MP. Also remembers place 43 as the point of return, which matt14.lua uses should everybody fall.
if be:MATisPlayer() == 1 then
    -- Puts one fallen player back into the stage at the given place, after a delay in frames.
    local generatePlayer = function(playerIndex, arg_1, delay)
    -- The missing MP as a negative number. The game fills HP and MP of a returning player with 0 HP; this takes the
    -- MP away again.
    local local_3 = (be:SYSctlPlayer("MP", "GETMMP", playerIndex, 0) - be:SYSctlPlayer("MP", "GETMP", playerIndex, 0)) * -1
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "GENERATE", arg_1, delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_HIDE", delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_ENTR", delay + 1)
    -- The values are player, amount, show the effect, set exactly. The last one leaves him with 1 HP.
    be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<0>/I<0>/I<1>", delay + 2)
    be:sd("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. local_3 .. ">", delay + 2)
end
    local local_1
    local ramNo
    local local_3
    local_1 = 0
    ramNo = 3
    -- Looks for players who have just entered: local_1 becomes 1 if there is one, ramNo is the lowest number among
    -- them.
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
        -- The place where that player stands; the fallen appear there.
        posStr = be:PLAYERgetPosStr(ramNo, 0, 0, 0)
        -- g_fall0 to g_fall3 are 1 while players 1 to 4 lie in a pit.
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
        -- From now on the place table g_posTbl43 is used if the whole party falls.
        g_fallPos = 43
    end
end
