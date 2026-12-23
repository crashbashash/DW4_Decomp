-- matz01.lua
-- Exit to dngq1b1e: when all players stand in the area, halts the timer and the action and asks whether to go there.
-- If the players decline, play goes on, and the timer too unless flag 115 (Mammos beaten) is on.

-- How the party leaves the stage; the shared helpers know "run", "stay" and "trans".
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
    -- The player who has just entered the area; he gets the question and makes the choice.
    local playerNo = be:MATgetPlayerNo()
    local hp = be:SYSctlPlayer("HP", "GETHP", playerNo, 0)
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- Only a player who still has HP is asked.
    if hp ~= 0 then
        -- The picture goes half dark and the question opens: i_zzstchgwb is its window, i_zzstchgwn the cursor for
        -- the choice.
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BHLFOUT30")
        be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "GENERATE", "SQ_OPEN", 10)
        be:DMsetSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GENERATE", 10)
        -- Waits until window and cursor are there, then until the player has chosen; then the window closes.
        be:DMchkSD("MODELCTRL", "i_zzstchgwb", playerNo, "ISRUN", "==0")
        be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "!=0")
        be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISSELECTNOW", "==1")
        be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "SQ_CLOSE")
        be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "==0")
        be:DMswtSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GETSELECT")
        -- First line chosen: go. Input goes off, the half dark picture gets light again (SQ_BHLFIN30), and the scene
        -- waits for that to end.
        be:DMcase(0)
        be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BHLFIN30", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BHLFIN30", "!=0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
        local local_2
        local local_3
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                local hp2 = be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
                if hp2 == 0 then
                    -- Waits until the model of a player with 0 HP is gone before the stage is left. Why this is
                    -- needed is not known.
                    be:DMchkSD("MODELCTRL", be:SYSgetPlayerName(playerIndex), playerIndex, "ISRUN", "!=0")
                end
            end
        end
        -- SQ_STCHANGE01 covers the picture; SQ_STCHANGELP means it is fully covered. Only then does the stage change.
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
        -- The party arrives in dngq1b1e at entrance 1.
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<1>", 10)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "dngq1b1e", 10)
        -- Second line chosen: stay. The picture gets light again and everybody may move.
        be:DMcase(1)
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
        -- After Mammos's death (flag 115) the timer stays stopped.
        if be:FLGisOn(115) == 0 then
            be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_RESTART", 30)
        end
        be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
        -- Cancelled: the same as declining.
        be:DMcase(-1)
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
        if be:FLGisOn(115) == 0 then
            be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_RESTART", 30)
        end
        be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
        be:DMswtEnd()
        be:DMrun()
    else
        -- The player who came in has 0 HP: no question, everybody may act again. The timer stopped above is not
        -- started again here.
        be:sd("PLAYER", nil, -1, "ONCTRL")
        be:sd("ENEMY", nil, -1, "ONCTRL")
    end
else
end
