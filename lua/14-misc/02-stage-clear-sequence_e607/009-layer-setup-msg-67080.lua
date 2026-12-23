-- first.lua
-- Runs when the practice stage begins. Clears the stage's flags and forbids the Gate Disk; while flag 503 (opening
-- already shown) is off, it plays the opening: the players enter, twelve pages explain attacking, jumping, guarding
-- and the Slam Attack, and the first enemy group comes.

-- The players cannot use the Gate Disk here.
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
-- 466: enemy group 03 has been finished once. No script of this stage asks for 467 and 468.
be:FLGset(466, 0)
be:FLGset(467, 0)
be:FLGset(468, 0)
-- 514: the first field box has been hit, which makes the g_tcounter00 object appear.
be:FLGset(514, 0)
-- 503: the opening has been shown. The restart script clears it, so the opening plays again after a restart.
if be:FLGisOn(503) == 0 and be:DMgetCount() == 0 then
    -- Player 1 controls the message window.
    g_messPlayerNo = 0
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:FLGset(503, 1)
    be:sd("PLAYER", nil, -1, "OFCTRL")
    local local_0
    -- The players come in one after another, 20 frames apart.
    local offset = 65
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "SQ_ENTR", offset)
            offset = offset + 20
        end
    end
    -- First page: an introduction to the basic attacks. Each page waits for a button.
    mswk67080 = "TALKFONT05/font00/I<5>"
    be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", offset + 60)
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "GENERATE", "SQ_OPEN", offset + 60)
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67080)
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    -- The buttons for the weapon attack, the jump and the guard.
    mswk67081 = "TALKFONT05/font00/I<6>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67081)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    -- Two pages on weapons: damage depends on the one equipped, and where to equip them.
    mswk67082 = "TALKFONT05/font00/I<7>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67082)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    mswk67083 = "TALKFONT05/font00/I<8>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67083)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    -- What the jump is good for.
    mswk67084 = "TALKFONT05/font00/I<9>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67084)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    -- Two pages on guarding: it lasts only a short time, so it must be timed.
    mswk67085 = "TALKFONT05/font00/I<10>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67085)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    mswk67086 = "TALKFONT05/font00/I<11>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67086)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    -- Two pages on the Slam Attack, which pushes enemies away.
    mswk67087 = "TALKFONT05/font00/I<12>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67087)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    mswk67088 = "TALKFONT05/font00/I<13>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67088)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    -- Two pages: now practice; the players lose no HP in this stage.
    mswk67089 = "TALKFONT05/font00/I<14>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67089)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    mswk67090 = "TALKFONT05/font00/I<15>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67090)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    -- The first enemies appear and stand still: group a00 while flag 382 is off, b00 when it is on. No script of this
    -- stage sets 382.
    if be:FLGisOn(382) == 0 then
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-a00", 10)
        be:DMsetSD("ENEMY", nil, -1, "OFCTRL", 15)
    elseif be:FLGisOn(382) == 1 then
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-b00", 10)
        be:DMsetSD("ENEMY", nil, -1, "OFCTRL", 15)
    end
    -- Last page: beating all enemies leads to the next lesson.
    mswk67091 = "TALKFONT05/font00/I<16>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67091)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "SQ_CLOSE")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "!=0")
    -- The status panels open again, then enemies, players and areas become active.
    local local_2
    be:DMsetSD("MODELCTRL", "i_stpnl00", 0, "SQ_OPEN")
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            be:DMsetSD("MODELCTRL", "i_stpnl01", playerIndex, "SQ_OPEN")
            be:DMsetSD("MODELCTRL", "i_stpnl02", playerIndex, be:SYSgetPlayerName(playerIndex))
            be:DMsetSD("MODELCTRL", "i_stpnl03", playerIndex, "SQ_OPENWN")
            be:DMsetSD("MODELCTRL", "i_stpnl04", playerIndex, "SQ_OPENWN")
        end
    end
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET")
    be:DMsetSD("ENEMY", nil, -1, "ONCTRL", 10)
    be:DMsetSD("PLAYER", nil, -1, "ONCTRL", 10)
    be:DMsetSD("MATCTRL", nil, -1, "RESTART")
    be:DMrun()
end
-- What g_gobuMode is for is not shown here.
g_gobuMode = 0
-- Runs on every start, with or without the opening: show the prepared parts of the stage and fade the picture in.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60", 5)
