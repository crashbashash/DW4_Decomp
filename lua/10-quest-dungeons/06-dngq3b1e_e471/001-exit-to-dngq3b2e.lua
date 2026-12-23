-- matz02.lua
-- Exit to dngq3b2e, for when all players stand in the area and no scene is playing. While flag 121 is off it uses the
-- usual stage change. Once it is on (the way back against the clock; no script of this stage sets it), it stops the
-- on-screen timer and asks with its own window, and the timer runs on if the players decline.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    if be:FLGisOn(121) == 0 then
        -- The usual helper asks whether to go and changes the stage; 0 is the entrance.
        funcStageChange("dngq3b2e", 0)
    else
        -- Way back against the clock: the countdown stands still while the question is open.
        be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
        -- The player who has just entered; the question window is his. If he has 0 HP, nothing is asked and everybody
        -- may move again.
        local playerNo = be:MATgetPlayerNo()
        local hp = be:SYSctlPlayer("HP", "GETHP", playerNo, 0)
        be:sd("PLAYER", nil, -1, "OFCTRL")
        be:sd("ENEMY", nil, -1, "OFCTRL")
        if hp ~= 0 then
            -- The picture goes half dark, then the question window and its cursor open.
            be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BHLFOUT30")
            be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "GENERATE", "SQ_OPEN", 10)
            be:DMsetSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GENERATE", 10)
            -- Waits until the window is there and a line has been chosen, closes the window and waits for the cursor
            -- to go.
            be:DMchkSD("MODELCTRL", "i_zzstchgwb", playerNo, "ISRUN", "==0")
            be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "!=0")
            be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISSELECTNOW", "==1")
            be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "SQ_CLOSE")
            be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "==0")
            be:DMswtSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GETSELECT")
            -- First line, yes: pads off, then wait until the half-dark cover has faded and is gone.
            be:DMcase(0)
            be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "DISABLE")
            be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BHLFIN30", "==0")
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BHLFIN30", "!=0")
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
            -- These two locals are never used.
            local local_2
            local local_3
            for playerIndex = 0, 3 do
                if be:SYSisJoinPlayer(playerIndex) == 1 then
                    -- A player who had 0 HP when the area was entered: the scene waits until his model is gone. The
                    -- reason is not stated.
                    local hp2 = be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
                    if hp2 == 0 then
                        be:DMchkSD("MODELCTRL", be:SYSgetPlayerName(playerIndex), playerIndex, "ISRUN", "!=0")
                    end
                end
            end
            -- SQ_STCHANGE01 closes the picture; SQ_STCHANGELP means it is closed. Only then does the stage change.
            be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01")
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
            be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
            be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 10)
            be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "dngq3b2e", 10)
            -- Second line, no: the picture gets light, everybody may act and the timer runs on.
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
    end
end
