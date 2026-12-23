-- matt11.lua
-- When a player falls into this area, sets his HP display to 0, takes all his HP and removes him. Once everybody who
-- plays has fallen and no backup chip (the capsule a fallen player leaves) is there, all return at the last
-- remembered place with 1 HP and the MP they had. If a chip lies there and no player is left standing,
-- end_g_000bcaps.lua brings them back instead.
if be:MATisPlayer() == 1 then
    -- Brings one player back after 'delay' frames; arg_1 is his place and direction from the table of the return
    -- place.
    local generatePlayer = function(playerIndex, arg_1, delay)
    -- The missing MP as a negative number: the game first fills HP and MP of a player with 0 HP, and this takes the
    -- missing MP away again.
    local local_3 = (be:SYSctlPlayer("MP", "GETMMP", playerIndex, 0) - be:SYSctlPlayer("MP", "GETMP", playerIndex, 0)) * -1
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "GENERATE", arg_1, delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_HIDE", delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_ENTR", delay + 1)
    -- Values: player, amount, show the healing effect, exact. The last 1 sets the HP instead of adding, which leaves
    -- him with 1 HP.
    be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<0>/I<0>/I<1>", delay + 2)
    be:sd("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. local_3 .. ">", delay + 2)
end
    local local_1
    for playerIndex = 0, 3 do
        -- Only a player who has just entered the area, so each fall counts once.
        if be:MATisRidePlayer(playerIndex) == 1 then
            -- Sets the HP bar and the HP number on the screen to 0. The other pit, matt10.lua, does not do this; why
            -- is not known.
            be:sd("METERCTRL", "hpmt", playerIndex, "SETPERCENT", "F<" .. 0 .. ">")
            be:sd("NUMBERCTRL", "hpnm", playerIndex, "SETVALUE", "I<" .. 0 .. ">")
            -- More than anybody can have, so his HP goes to 0.
            be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<-99999>")
            -- g_fall0 to g_fall3 remember which of players 1 to 4 lie in a pit.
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
            -- Has everybody who plays fallen? If not, the others go on, and reaching a return place (matt12.lua to
            -- matt15.lua) brings the fallen back.
            if playerCount == local_6 then
                local local_7 = 0
                -- Counts the backup chips still there, one possible for each player. With one left the return is not
                -- started here but by end_g_000bcaps.lua.
                local_7 = be:MDLisLive("g_000bcaps", 0) + be:MDLisLive("g_000bcaps", 1) + be:MDLisLive("g_000bcaps", 2) + be:MDLisLive("g_000bcaps", 3)
                if local_7 == 0 then
                    -- The enemies stand still until the players are back, and the screen goes dark.
                    be:sd("ENEMY", nil, -1, "OFCTRL")
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
                    local local_8
                    -- g_fallPos is the return place reached last, set by matt12.lua (35) to matt15.lua (38). Each
                    -- table holds one position per player.
                    if g_fallPos == 35 then
                        local_8 = g_posTbl35
                    elseif g_fallPos == 36 then
                        local_8 = g_posTbl36
                    elseif g_fallPos == 37 then
                        local_8 = g_posTbl37
                    elseif g_fallPos == 38 then
                        local_8 = g_posTbl38
                    else
                        -- Developers' warning that no valid return place is set; nothing is shown in the finished
                        -- game.
                        be:MsgBox("ポジション取得にミスがあります。g_fallPos=", g_fallPos)
                    end
                    -- The areas are switched off while the players are put back, so that none of their scripts runs
                    -- meanwhile.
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
                    -- After the return the areas work again and the picture gets light; the enemies act again 90
                    -- frames after the start.
                    be:DMsetSD("MATCTRL", nil, -1, "RESTART", 40)
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 40)
                    be:sd("ENEMY", nil, -1, "ONCTRL", 90)
                    be:DMrun()
                end
            end
        end
    end
end
