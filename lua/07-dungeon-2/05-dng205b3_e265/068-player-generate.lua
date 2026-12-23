-- matt18.lua, matt19.lua, matt20.lua, matt21.lua, matt22.lua
-- Turns the quicksand off when a player enters or leaves one of these five areas. When somebody steps in, players who
-- fell into a pit earlier come back beside him with 1 HP and their former MP. It also remembers 53 as the place where
-- players are to return after a later fall.
stageLocalFuncQuickSandOff()
if be:MATisPlayer() == 1 then
    -- Brings one fallen player back at the given place: hidden at first, then with his entrance.
    local generatePlayer = function(playerIndex, arg_1, delay)
    -- The MP he lacks, as a negative number: the game fills HP and MP of a returning player, and this is taken away
    -- again.
    local local_3 = (be:SYSctlPlayer("MP", "GETMMP", playerIndex, 0) - be:SYSctlPlayer("MP", "GETMP", playerIndex, 0)) * -1
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "GENERATE", arg_1, delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_HIDE", delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_ENTR", delay + 1)
    -- The last value 1 sets the HP instead of adding to it: he is left with 1 HP.
    be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<0>/I<0>/I<1>", delay + 2)
    be:sd("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. local_3 .. ">", delay + 2)
end
    local local_1
    local ramNo
    local local_3
    local_1 = 0
    ramNo = 3
    -- Finds the lowest-numbered player who has just stepped in; the fallen ones appear where he is.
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
        -- g_fall0 to g_fall3 are 1 for players 1 to 4 who fell; the fall areas matt23.lua to matt25.lua set them.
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
        -- 53 stands for the places in g_posTbl53, set in first.lua; end_g_000bcaps.lua returns fallen players by the
        -- place of the fall.
        g_fallPos = 53
    end
end
