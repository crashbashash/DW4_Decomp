-- matt11.lua, matt12.lua, matt10.lua
-- Runs when a player enters or leaves one of three areas where the pull of the quicksand ends. Whoever has just
-- entered is no longer pulled, and all players who fell in matt13.lua come back at his place, with 1 HP and the MP
-- they had before.
stageLocalFuncQuickSandOff()
if be:MATisPlayer() == 1 then
    -- Brings one player back at the place arg_1 after 'delay' frames: put into the stage hidden, then his entrance is
    -- played.
    local generatePlayer = function(playerIndex, arg_1, delay)
    -- The MP he lacks, as a negative number. The game fills up HP and MP of a player with 0 HP; this takes the
    -- surplus away again.
    local local_3 = (be:SYSctlPlayer("MP", "GETMMP", playerIndex, 0) - be:SYSctlPlayer("MP", "GETMP", playerIndex, 0)) * -1
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "GENERATE", arg_1, delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_HIDE", delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_ENTR", delay + 1)
    -- The fourth value sets the HP instead of adding: he has 1 HP.
    be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<0>/I<0>/I<1>", delay + 2)
    be:sd("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. local_3 .. ">", delay + 2)
end
    local local_1
    local ramNo
    local local_3
    local_1 = 0
    ramNo = 3
    -- Looks for players who have just stepped in; ramNo becomes the lowest number among them.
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
        -- g_fall0 to g_fall3 are 1 for each player who has fallen and is out of the stage.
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
        -- 61 is also the number of the table g_posTbl61, the return places matt13.lua uses. g_fallPos is set only
        -- here, and no script of this stage reads it.
        g_fallPos = 61
    end
end
