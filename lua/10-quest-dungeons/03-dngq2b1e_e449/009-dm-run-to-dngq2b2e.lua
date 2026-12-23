-- matz02.lua
-- Exit to the quest's next stage: when all players stand in the area and no scene is playing, stops the clock and
-- asks whether to go on. Yes leads to dngq2b2e on normal difficulty and to dngq2b2h on hard and very hard; no or
-- cancel lets the clock run again.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    -- The quest's clock stands still while the question is open.
    be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
    -- The player who has just entered the area gets the question; 0, player 1, also when nobody has just entered.
    local playerNo = be:MATgetPlayerNo()
    local hp = be:SYSctlPlayer("HP", "GETHP", playerNo, 0)
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- Only a player who still has HP is asked. Otherwise all may move again, but the clock is not restarted here.
    if hp ~= 0 then
        -- Half darkens the picture and opens the question: i_zzstchgwb is the window, i_zzstchgwn the cursor in it.
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BHLFOUT30")
        be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "GENERATE", "SQ_OPEN", 10)
        be:DMsetSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GENERATE", 10)
        -- Waits until the window is there and the player has chosen, then closes it.
        be:DMchkSD("MODELCTRL", "i_zzstchgwb", playerNo, "ISRUN", "==0")
        be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "!=0")
        be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISSELECTNOW", "==1")
        be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "SQ_CLOSE")
        be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "==0")
        be:DMswtSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GETSELECT")
        -- First line, yes: input off, the half dark picture becomes light again, and the scene waits until that is
        -- over.
        be:DMcase(0)
        be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BHLFIN30", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BHLFIN30", "!=0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
        local local_2
        local local_3
        -- Waits until the model of each player with 0 HP is gone before the stage is left. Why is not said in the
        -- script.
        for playerIndex = 0, 3 do
            if be:SYSisJoinPlayer(playerIndex) == 1 then
                local hp2 = be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
                if hp2 == 0 then
                    be:DMchkSD("MODELCTRL", be:SYSgetPlayerName(playerIndex), playerIndex, "ISRUN", "!=0")
                end
            end
        end
        -- Closes the picture and waits until it is fully covered; then the stage changes, to its usual entrance 0.
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
        be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 10)
        if be:SYSgetDifficulty() == 0 then
            be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "dngq2b2e", 10)
        else
            be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "dngq2b2h", 10)
        end
        -- Second line, no: picture light again, everybody acts again and the clock goes on.
        be:DMcase(1)
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
        be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_RESTART", 30)
        be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
        -- Cancelled: the same as no.
        be:DMcase(-1)
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
        be:DMsetSD("MODELCTRL", "i_timenm0", 0, "SQ_RESTART", 30)
        be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 30)
        be:DMswtEnd()
        be:DMrun()
    else
        be:sd("PLAYER", nil, -1, "ONCTRL")
        be:sd("ENEMY", nil, -1, "ONCTRL")
    end
else
end
