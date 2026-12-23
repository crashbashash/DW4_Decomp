-- matz01.lua
-- The way out of the stage to stagML11. With flag 121 on (the way back against the clock) and all players in the
-- area, it stops the timer, sets flag 386 (the middle of the quest Forbidden Shrine) and plays a closing scene: three
-- messages, the music fades, the players walk off and the stage changes.

-- Flag 121: the way back against the clock. No script of this stage sets it.
if be:FLGisOn(121) == 1 then
    if be:MATisAllPlayer() == 1 and be:DMgetCount() <= 0 then
        -- -1: no scene is playing, but a shop or status window is open. It is closed first.
        if be:DMgetCount() == -1 then
            be:sd("SUBWND", nil, -1, "REMOVE")
            be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
        end
        -- The first player who has just entered, or player 0 when nobody has. With 0 HP he does not start the scene.
        g_messPlayerNo = be:MATgetPlayerNo()
        local hp = be:SYSctlPlayer("HP", "GETHP", g_messPlayerNo, 0)
        if hp ~= 0 then
            -- Flag 386: the middle of the quest Forbidden Shrine. No script of this stage asks for it.
            be:FLGset(386, 1)
            be:sd("MODELCTRL", "i_timenm0", 0, "SQ_STOP")
            be:sd("PLAYER", nil, -1, "OFCTRL")
            be:sd("ENEMY", nil, -1, "OFCTRL")
            -- The scene begins: the players' displays are hidden and the message window opens.
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
            be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE02")
            be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN", 60)
            be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER", 60)
            g_talk = "mess"
            g_page = 0
            g_messPlayerNo = 0
            be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
            be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
            be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
            -- Three pages without a speaker, each waits for a button.
            funcOneMessage(mswk61062)
            funcOneMessage(mswk61063)
            funcOneMessage(mswk61064)
            be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
            be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
            -- The music QS_HURRY fades out within a second, then stops; meanwhile the players walk off.
            be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "QS_HURRY/F<1.0>/F<0.0>/F<60>")
            be:DMsetSD("SOUND", nil, -1, "BGMSTOP", 61)
            be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWALK", 30)
            be:DMsetSD("PLAYER", nil, -1, "SQ_DEMOWAIT", 90)
            -- On to stagML11, at its usual entrance.
            be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 90)
            be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 90)
            be:DMrun()
        end
    end
else
    -- Flag 121 is off: the area is dead for the rest of this stay.
    be:MATsetRun(0)
end
