-- matt24.lua
-- Takes all HP from a player who falls into this area and removes him. Once everybody has fallen and no backup chip
-- of a fallen player is left, the screen goes dark and all return at the places of table g_posTbl52 (set in
-- first.lua) with 1 HP and their former MP.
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
    for playerIndex = 0, 3 do
        if be:MATisRidePlayer(playerIndex) == 1 then
            be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<-99999>")
            -- Notes who fell. If others still play, he returns when one of them steps into an area of matt10.lua to
            -- matt22.lua.
            if playerIndex == 0 then
                g_fall0 = 1
            elseif playerIndex == 1 then
                g_fall1 = 1
            elseif playerIndex == 2 then
                g_fall2 = 1
            else
                g_fall3 = 1
            end
            be:sd("PLAYER", nil, playerIndex, "REMOVE")
            local playerCount
            playerCount = be:SYSgetPlayerNinzu()
            local local_6
            local_6 = g_fall0 + g_fall1 + g_fall2 + g_fall3
            -- Everybody who plays has fallen, so nobody is left to bring the others back.
            if playerCount == local_6 then
                local local_7 = 0
                -- Counts the backup chips fallen players leave. If one lies there, end_g_000bcaps.lua sees to the
                -- return, as it runs when no player is left standing.
                local_7 = be:MDLisLive("g_000bcaps", 0) + be:MDLisLive("g_000bcaps", 1) + be:MDLisLive("g_000bcaps", 2) + be:MDLisLive("g_000bcaps", 3)
                if local_7 == 0 then
                    be:sd("ENEMY", nil, -1, "OFCTRL")
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
                    local local_8
                    -- The return places that belong to this fall area, one for each player.
                    local_8 = g_posTbl52
                    -- The areas on the ground do not react until the players are back in place.
                    be:DMsetSD("MATCTRL", nil, -1, "PAUSE", 0)
                    if g_fall0 == 1 then
                        generatePlayer(0, local_8[1], 30)
                        g_fall0 = 0
                    end
                    if g_fall1 == 1 then
                        generatePlayer(1, local_8[2], 30)
                        g_fall1 = 0
                    end
                    if g_fall2 == 1 then
                        generatePlayer(2, local_8[3], 30)
                        g_fall2 = 0
                    end
                    if g_fall3 == 1 then
                        generatePlayer(3, local_8[4], 30)
                        g_fall3 = 0
                    end
                    be:DMsetSD("MATCTRL", nil, -1, "RESTART", 40)
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 40)
                    -- The enemies, stopped above, act again after one and a half seconds.
                    be:sd("ENEMY", nil, -1, "ONCTRL", 90)
                    be:DMrun()
                end
            end
        end
    end
end
