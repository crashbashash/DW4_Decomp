-- hit_g_evenconsz05.lua
-- Runs when one of the four g_evenconsz05 consoles is hit. Console 0 needs a special ID key; the others must be
-- operated in the order 2, 3, 1 to start keys of the Protection System. The last one also needs flag 3 (Death
-- Valley's boss is beaten); it reports that Seraphimon is back, plays a scene and leads to stage stagML02.
mswk64000 = "TALKFONT01/font00/I<109>"
mswk64001 = "TALKFONT01/font00/I<110>"
mswk64004 = "TALKFONT01/font00/I<111>"
mswk64005 = "TALKFONT01/font00/I<112>"
be:MDLsetDMGTurn(0)
-- Console 0: entry 3 of the party's key items is the ID key it asks for. It stands apart from the order of the other
-- three.
if be:SYSctlFlagFolder("IS", 3) == 1 and be:MDLgetRamNo() == 0 and be:MDLgetHp() > 0 then
    -- Takes the console's HP, so that this part, which asks for HP above 0, does not run again.
    be:MDLaddHp(-100)
    if be:DMgetCount() == 0 then
        g_messPlayerNo = be:BLTgetShootRamNo()
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
        be:sd("PLAYER", nil, -1, "OFCTRL")
        be:sd("ENEMY", nil, -1, "OFCTRL")
        be:sd("MODELCTRL", "g_evenconsz05", 0, "SQ_SWOF")
        funcOpenMessage("mess")
        funcOneMessage(mswk64001)
        funcCloseMessage("mess")
        be:DMrun()
        -- Flags 329, 330, 331 and 332 say that console 0, 1, 2 and 3 has been operated; start.lua then shows it as
        -- already set.
        be:FLGset(329, 1)
    end
end
-- Console 2, the first of the row. Flag 321 releases it; no script of this stage sets that flag.
if be:FLGisOn(321) == 1 and be:MDLgetRamNo() == 2 and be:MDLgetHp() > 0 then
    be:MDLaddHp(-100)
    if be:DMgetCount() == 0 then
        g_messPlayerNo = be:BLTgetShootRamNo()
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
        be:sd("PLAYER", nil, -1, "OFCTRL")
        be:sd("ENEMY", nil, -1, "OFCTRL")
        be:DMsetSD("MODELCTRL", "g_evenconsz05", 2, "SQ_SWOF")
        funcOpenMessage("mess")
        funcOneMessage(mswk64005)
        funcCloseMessage("mess")
        -- The next console, number 3, lights up.
        be:DMsetSD("MODELCTRL", "g_evenconsz05", 3, "SQ_SWON", 90)
        be:DMrun()
        be:FLGset(331, 1)
    end
end
-- Console 3 works once console 2 has been operated (flag 331), and then lights console 1.
if be:FLGisOn(331) == 1 and be:MDLgetRamNo() == 3 and be:MDLgetHp() > 0 then
    be:MDLaddHp(-100)
    if be:DMgetCount() == 0 then
        g_messPlayerNo = be:BLTgetShootRamNo()
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
        be:sd("PLAYER", nil, -1, "OFCTRL")
        be:sd("ENEMY", nil, -1, "OFCTRL")
        be:DMsetSD("MODELCTRL", "g_evenconsz05", 3, "SQ_SWOF")
        funcOpenMessage("mess")
        funcOneMessage(mswk64005)
        funcCloseMessage("mess")
        be:DMsetSD("MODELCTRL", "g_evenconsz05", 1, "SQ_SWON", 90)
        be:DMrun()
        be:FLGset(332, 1)
    end
end
-- Console 1, the last: works once console 3 has been operated (flag 332).
if be:FLGisOn(332) == 1 and be:MDLgetRamNo() == 1 and be:MDLgetHp() > 0 then
    be:MDLaddHp(-100)
    -- Flag 324 remembers that the closing scene has been started, so it plays only once.
    if be:FLGisOn(3) == 1 and be:FLGisOn(324) == 0 and be:DMgetCount() == 0 then
        be:FLGset(330, 1)
        be:FLGset(324, 1)
        g_messPlayerNo = be:MATgetPlayerNo()
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
        be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
        be:DMsetSD("MODELCTRL", "g_evenconsz05", 1, "SQ_SWOF")
        be:DMchkSD("MODELCTRL", "g_evenconsz05", 1, "ISSEQNAME", "SQ_SWOF", "!=0")
        be:sd("ENEMY", nil, -1, "OFCTRL")
        be:sd("PLAYER", nil, -1, "OFCTRL")
        -- The two pieces of music fade out within a second and the scene's own, DM_SERAF, is made ready.
        be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "QS_HURRY/F<1.0>/F<0.0>/F<60>")
        be:DMsetSD("SOUND", nil, -1, "BGMSTOP", "QS_HURRY", 61)
        be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "AM_OFNI2/F<1.0>/F<0.0>/F<60>")
        be:DMsetSD("SOUND", nil, -1, "BGMSTOP", "AM_OFNI2", 61)
        be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "DM_SERAF", 65)
        be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
        -- The players are put close together at one place for the scene.
        be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<370,40,-340>/V<0,-90,0>")
        be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<390,40,-340>/V<0,-90,0>")
        be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<380,40,-345>/V<0,-90,0>")
        be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<380,40,-335>/V<0,-90,0>")
        funcOpenMessage("mess")
        mswk30401 = "TALKFONT01/font00/I<113>"
        -- The message says that the emergency system is set up and Seraphimon is reloaded.
        funcOneMessage(mswk30401)
        funcCloseMessage("mess", "demo")
        be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
        be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "DM_SERAF")
        -- The scene's camera shows the hiding box: it is switched on, r_hidingboxz05 starts to move at frame 340, and
        -- the box is hidden at 500.
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "serademo")
        be:DMsetSD("MODELCTRL", "g_hidingboxz05", 0, "SQ_SWON", 10)
        be:DMsetSD("MODELCTRL", "r_hidingboxz05", 0, "SQ_GO", 340)
        be:DMsetSD("MODELCTRL", "g_hidingboxz05", 0, "SQ_SWOF", 340)
        be:DMsetSD("MODELCTRL", "g_hidingboxz05", 0, "SQ_HIDE", 500)
        be:sd("MODELCTRL", nil, -1, "OFCTRL")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 500)
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", 530)
        -- The party arrives in stagML02 at entrance 2.
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<2>", 630)
        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 630)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML02", 630)
        be:DMrun()
    end
end
-- From here on the refusals. Console 0 without the ID key: a message says that a special key is required.
if be:SYSctlFlagFolder("IS", 3) == 0 and be:MDLgetRamNo() == 0 and be:DMgetCount() == 0 then
    g_messPlayerNo = be:BLTgetShootRamNo()
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    funcOpenMessage("mess")
    funcOneMessage(mswk64000)
    funcCloseMessage("mess")
    be:DMrun()
end
-- Consoles 1, 2 and 3 before their turn: a message says that the switch cannot be set in the current state.
if be:FLGisOn(332) == 0 and be:MDLgetRamNo() == 1 and be:DMgetCount() == 0 then
    g_messPlayerNo = be:BLTgetShootRamNo()
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    funcOpenMessage("mess")
    funcOneMessage(mswk64004)
    funcCloseMessage("mess")
    be:DMrun()
end
if be:FLGisOn(321) == 0 and be:MDLgetRamNo() == 2 and be:DMgetCount() == 0 then
    g_messPlayerNo = be:BLTgetShootRamNo()
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    funcOpenMessage("mess")
    funcOneMessage(mswk64004)
    funcCloseMessage("mess")
    be:DMrun()
end
if be:FLGisOn(331) == 0 and be:MDLgetRamNo() == 3 and be:DMgetCount() == 0 then
    g_messPlayerNo = be:BLTgetShootRamNo()
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    funcOpenMessage("mess")
    funcOneMessage(mswk64004)
    funcCloseMessage("mess")
    be:DMrun()
end
