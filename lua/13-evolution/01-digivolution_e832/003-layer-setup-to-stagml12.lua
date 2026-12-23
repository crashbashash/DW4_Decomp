-- first.lua
-- Plays the digivolution when the stage begins: with music, each changing player's old Digimon appears, a white flash
-- follows and the new Digimon shows itself. Then the picture goes dark and the game moves on to stage stagML12, by
-- entrance 3. What place stagML12 is, this stage's scripts do not show.
be:sd("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
-- Puts one player's change on the scene's list: old model, new model, copy number. Copy 4 is the full-screen set, 0
-- to 3 are those of players 1 to 4.
local local_0 = function(infoName, infoName2, ramNo)
    -- The background opens and the old Digimon makes its entrance; the scene waits until that has begun and ended.
    be:DMsetSD("MODELCTRL", "g_changebg", ramNo, "SQ_OPEN", 30)
    be:DMsetSD("MODELCTRL", infoName, ramNo, "SQ_ENTR", 30)
    be:DMchkSD("MODELCTRL", infoName, ramNo, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", infoName, ramNo, "ISSEQNAME", "SQ_ENTR", "==0")
    be:DMchkSD("MODELCTRL", infoName, ramNo, "ISSEQNAME", "SQ_ENTR", "!=0")
    -- The old Digimon vanishes, i_evoline closes and the effect g_dchange plays to its end.
    be:DMsetSD("MODELCTRL", infoName, ramNo, "SQ_ERAS")
    be:DMsetSD("MODELCTRL", "i_evoline", ramNo, "SQ_CLOSE")
    be:DMsetSD("MODELCTRL", "g_dchange", ramNo, "SQ_ACT2", 15)
    be:DMchkSD("MODELCTRL", "g_dchange", ramNo, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "g_dchange", ramNo, "ISSEQNAME", "SQ_ACT2", "==0")
    be:DMchkSD("MODELCTRL", "g_dchange", ramNo, "ISSEQNAME", "SQ_ACT2", "!=0")
    -- White covers the picture; behind it the effect and the old background are exchanged for the new background.
    be:DMsetSD("MODELCTRL", "i_evowipe", ramNo, "GENERATE", "SQ_WTOUT00/V<0.0,0.0,0.0>/V<0,0,0>")
    be:DMchkSD("MODELCTRL", "i_evowipe", ramNo, "ISRUN", "==0")
    be:DMsetSD("MODELCTRL", "g_dchange", ramNo, "SQ_ERAS")
    be:DMsetSD("MODELCTRL", "g_changebg", ramNo, "SQ_ERAS")
    be:DMsetSD("MODELCTRL", "g_changebg2", ramNo, "GENERATE", "V<0.0,0.0,0.0>/V<0,0,0>")
    -- The white fades away within 20 frames.
    be:DMsetSD("MODELCTRL", "i_evowipe", ramNo, "SQ_WTIN20")
    be:DMchkSD("MODELCTRL", "i_evowipe", ramNo, "ISSEQNAME", "SQ_WTIN20", "==0")
    be:DMchkSD("MODELCTRL", "i_evowipe", ramNo, "ISSEQNAME", "SQ_WTIN20", "!=0")
    -- The new Digimon shows itself with its SQ_ENJOY sequence.
    be:DMsetSD("MODELCTRL", infoName2, ramNo, "SQ_ENJOY")
    be:DMchkSD("MODELCTRL", infoName2, ramNo, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", infoName2, ramNo, "ISSEQNAME", "SQ_ENJOY", "==0")
    -- The new background is stopped in its movement 80 frames later.
    be:DMsetSD("MODELCTRL", "g_changebg2", ramNo, "ONFREEZE", 80)
    be:DMchkSD("MODELCTRL", infoName2, ramNo, "ISSEQNAME", "SQ_ENJOY", "!=0")
end
-- Both sounds are loaded paused and started only when all are ready.
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "DM_EVOLV")
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "AM_EVOLV")
be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "DM_EVOLV")
be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "AM_EVOLV", 25)
be:DMrun()
-- The black cover that start.lua placed fades away.
be:sd("MODELCTRL", "i_evowipe", 4, "SQ_BLIN20", 5)
-- One player alone, counted in start.lua: his change fills the screen.
if g_joincount == 1 then
    local_0(g_oldNameP1, g_nowNameP1, 4)
    -- After the change the picture goes dark and the party leaves for stagML12, entrance 3.
    be:DMsetSD("MODELCTRL", "i_evowipe", 4, "GENERATE", "SQ_BLOUT20/V<0.0,0.0,0.0>/V<0,0,0>", 90)
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 120)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML12", 120)
    be:DMrun()
-- Several players, but only one whose form changed (g_evocount): his change is shown full screen.
elseif g_evocount == 1 then
    if g_oldNameP1 ~= g_nowNameP1 then
        local_0(g_oldNameP1, g_nowNameP1, 4)
    elseif g_oldNameP2 ~= g_nowNameP2 then
        local_0(g_oldNameP2, g_nowNameP2, 4)
    elseif g_oldNameP3 ~= g_nowNameP3 then
        local_0(g_oldNameP3, g_nowNameP3, 4)
    elseif g_oldNameP4 ~= g_nowNameP4 then
        local_0(g_oldNameP4, g_nowNameP4, 4)
    end
    be:DMsetSD("MODELCTRL", "i_evowipe", 4, "GENERATE", "SQ_BLOUT20/V<0.0,0.0,0.0>/V<0,0,0>", 90)
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 120)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML12", 120)
    be:DMrun()
-- Several changes: one scene for each changing player, with his own copies of the models.
else
    local local_1
    local count = 0
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            if playerIndex == 0 then
                if g_oldNameP1 ~= g_nowNameP1 then
                    local_0(g_oldNameP1, g_nowNameP1, 0)
                    count = count + 1
                    -- Only the first changing player's scene carries the dark picture and the stage change, so that
                    -- the stage is left once.
                    if count > 1 then
                        be:DMrun()
                    else
                        be:DMsetSD("MODELCTRL", "i_evowipe", 4, "GENERATE", "SQ_BLOUT20/V<0.0,0.0,0.0>/V<0,0,0>", 90)
                        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 120)
                        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML12", 120)
                        be:DMrun()
                    end
                else
                end
            elseif playerIndex == 1 then
                if g_oldNameP2 ~= g_nowNameP2 then
                    local_0(g_oldNameP2, g_nowNameP2, 1)
                    count = count + 1
                    if count > 1 then
                        be:DMrun()
                    else
                        be:DMsetSD("MODELCTRL", "i_evowipe", 4, "GENERATE", "SQ_BLOUT20/V<0.0,0.0,0.0>/V<0,0,0>", 90)
                        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 120)
                        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML12", 120)
                        be:DMrun()
                    end
                else
                end
            elseif playerIndex == 2 then
                if g_oldNameP3 ~= g_nowNameP3 then
                    local_0(g_oldNameP3, g_nowNameP3, 2)
                    count = count + 1
                    if count > 1 then
                        be:DMrun()
                    else
                        be:DMsetSD("MODELCTRL", "i_evowipe", 4, "GENERATE", "SQ_BLOUT20/V<0.0,0.0,0.0>/V<0,0,0>", 90)
                        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 120)
                        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML12", 120)
                        be:DMrun()
                    end
                else
                end
            elseif playerIndex == 3 and g_oldNameP4 ~= g_nowNameP4 then
                local_0(g_oldNameP4, g_nowNameP4, 3)
                count = count + 1
                if count > 1 then
                    be:DMrun()
                else
                    be:DMsetSD("MODELCTRL", "i_evowipe", 4, "GENERATE", "SQ_BLOUT20/V<0.0,0.0,0.0>/V<0,0,0>", 90)
                    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<3>", 120)
                    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML12", 120)
                    be:DMrun()
                end
            else
            end
        elseif playerIndex == 0 then
        elseif playerIndex == 1 then
        elseif playerIndex == 2 then
        elseif playerIndex == 3 then
        end
    end
end
-- Takes the loading picture away and makes all layers visible; the scenes started above go on by themselves.
funcFirstLayerSet()
