-- matt05.lua
-- The pit between the platforms before Apocalymon's gate: a player who falls in loses all HP and is removed. Once
-- everybody has fallen and no backup chip of a defeated player is left, all return at the landing entered last, with
-- 1 HP and the MP they had. While somebody still stands, reaching a landing brings the fallen back.
if be:MATisPlayer() == 1 then
    -- Puts one player back at a place, after a delay in frames.
    local generatePlayer = function(playerIndex, arg_1, delay)
    -- The missing MP as a negative number: the game fills HP and MP of a player with 0 HP, and this takes the MP away
    -- again.
    local local_3 = (be:SYSctlPlayer("MP", "GETMMP", playerIndex, 0) - be:SYSctlPlayer("MP", "GETMP", playerIndex, 0)) * -1
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "GENERATE", arg_1, delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_HIDE", delay)
    be:sd("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_ENTR", delay + 1)
    -- Values: player, amount, show the healing effect, set instead of add. The last one leaves the player with 1 HP.
    be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<0>/I<0>/I<1>", delay + 2)
    be:sd("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. local_3 .. ">", delay + 2)
end
    local local_1
    for playerIndex = 0, 3 do
        -- Only a player who has just come into the pit area.
        if be:MATisRidePlayer(playerIndex) == 1 then
            be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<-99999>")
            -- g_fall0 to g_fall3 remember who has fallen; the landings and end_g_000bcaps.lua use them too.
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
            -- Has everybody who plays fallen?
            if playerCount == local_6 then
                local local_7 = 0
                -- g_000bcaps is the backup chip a defeated player leaves. While one is there nothing happens here:
                -- end_g_000bcaps.lua runs when no player is left standing, and brings the fallen back.
                local_7 = be:MDLisLive("g_000bcaps", 0) + be:MDLisLive("g_000bcaps", 1) + be:MDLisLive("g_000bcaps", 2) + be:MDLisLive("g_000bcaps", 3)
                if local_7 == 0 then
                    be:sd("ENEMY", nil, -1, "OFCTRL")
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
                    local local_8
                    -- g_fallPos stands for the landing entered last, 11 or 12; each has a table with one place per
                    -- player.
                    if g_fallPos == 11 then
                        local_8 = g_posTbl11
                    elseif g_fallPos == 12 then
                        local_8 = g_posTbl12
                    else
                        -- The developers' warning that the position is wrong; the finished game shows nothing.
                        be:MsgBox("ポジション取得にミスがあります。g_fallPos=", g_fallPos)
                    end
                    -- The areas pause while the picture is dark and the players are put back.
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
                    be:sd("ENEMY", nil, -1, "ONCTRL", 90)
                    be:DMrun()
                end
            end
        end
    end
end
