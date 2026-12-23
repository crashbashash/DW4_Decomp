-- matt13.lua
-- Runs when a player enters or leaves the area into which one falls. A living player who enters loses all HP and is
-- removed. If all players have fallen and no backup chip is left, the screen goes dark and everybody comes back at
-- fixed places with 1 HP and the MP they had before.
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
    for playerIndex = 0, 3 do
        -- Only a player who has just entered and still has HP counts as falling.
        if be:MATisRidePlayer(playerIndex) == 1 and be:SYSctlPlayer("HP", "GETHP", playerIndex, 0) ~= 0 then
            be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<-99999>")
            -- Remember who fell: matt10 to matt12 bring these players back when somebody else enters their areas.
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
            -- local_6 is the number of fallen players; the rest happens only when it equals the number who play.
            local_6 = g_fall0 + g_fall1 + g_fall2 + g_fall3
            if playerCount == local_6 then
                local local_7 = 0
                -- g_000bcaps is the backup chip a fallen player leaves. While one of the four is there, nobody is
                -- brought back here.
                local_7 = be:MDLisLive("g_000bcaps", 0) + be:MDLisLive("g_000bcaps", 1) + be:MDLisLive("g_000bcaps", 2) + be:MDLisLive("g_000bcaps", 3)
                if local_7 == 0 then
                    -- Enemies stand still while the screen goes dark and the players are put back; they act again
                    -- after 90 frames.
                    be:sd("ENEMY", nil, -1, "OFCTRL")
                    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30")
                    local local_8
                    -- g_posTbl61 holds the four return places, one for each player.
                    local_8 = g_posTbl61
                    -- The areas are paused so that moving the players does not set off their scripts.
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
