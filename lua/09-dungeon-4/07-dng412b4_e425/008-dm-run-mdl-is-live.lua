-- matt14.lua
-- Takes a player who falls into this area out of play with no HP. Once everybody who plays has fallen and no backup
-- chip of a fallen player is left, the screen goes dark and all return at the last remembered safe place with 1 HP
-- and the MP they had before.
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
    for playerIndex = 0, 3 do
        -- True for a player who has just entered the area, that is, has just fallen.
        if be:MATisRidePlayer(playerIndex) == 1 then
            -- Takes all HP. g_fall0 to g_fall3 then note which of players 1 to 4 have fallen.
            be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<-99999>")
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
            -- Goes on only if everybody who plays has fallen. Otherwise a teammate who reaches safe ground brings
            -- them back (matt16.lua to matt19.lua).
            if playerCount == local_6 then
                local local_7 = 0
                -- Counts the backup chips fallen players have left. If one is there, the return is left to
                -- end_g_000bcaps.lua, which runs when a chip lies there and no player is left standing.
                local_7 = be:MDLisLive("g_000bcaps", 0) + be:MDLisLive("g_000bcaps", 1) + be:MDLisLive("g_000bcaps", 2) + be:MDLisLive("g_000bcaps", 3)
                if local_7 == 0 then
                    -- Enemies stand still and the screen goes dark while the players are put back.
                    be:sd("ENEMY", nil, -1, "OFCTRL")
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
                    local local_8
                    -- Number of the safe place reached last, set by matt16.lua (41) to matt19.lua (44). Each table
                    -- holds one starting place per player.
                    if g_fallPos == 41 then
                        local_8 = g_posTbl41
                    elseif g_fallPos == 42 then
                        local_8 = g_posTbl42
                    elseif g_fallPos == 43 then
                        local_8 = g_posTbl43
                    elseif g_fallPos == 44 then
                        local_8 = g_posTbl44
                    else
                        -- The developers' warning that no place was found, g_fallPos being none of the four; the
                        -- finished game does not show it.
                        be:MsgBox("ポジション取得にミスがあります。g_fallPos=", g_fallPos)
                    end
                    -- The areas are paused while the players are put back, and work again when the picture returns.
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
                    -- Enemies act again after 90 frames, one and a half seconds.
                    be:sd("ENEMY", nil, -1, "ONCTRL", 90)
                    be:DMrun()
                end
            end
        end
    end
end
