-- hit_g_evenconsz05.lua
-- Runs when a g_evenconsz05 console is hit: shows a message or switches it off. Console 0 needs entry 3 of the flag
-- folder, 2 needs flag 321, then 3 and 1 follow in turn; 1 also needs flag 3 (Death Valley's boss is beaten), plays a
-- scene and leads to stagML02.
mswk64000 = "TALKFONT01/font00/I<109>"
mswk64001 = "TALKFONT01/font00/I<110>"
mswk64004 = "TALKFONT01/font00/I<111>"
mswk64005 = "TALKFONT01/font00/I<112>"
be:MDLsetDMGTurn(0)
if be:SYSctlFlagFolder("IS", 3) == 1 and be:MDLgetRamNo() == 0 and be:MDLgetHp() > 0 then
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
        be:FLGset(329, 1)
    end
end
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
        be:DMsetSD("MODELCTRL", "g_evenconsz05", 3, "SQ_SWON", 90)
        be:DMrun()
        be:FLGset(331, 1)
    end
end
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
if be:FLGisOn(332) == 1 and be:MDLgetRamNo() == 1 and be:MDLgetHp() > 0 then
    be:MDLaddHp(-100)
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
        be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "QS_HURRY/F<1.0>/F<0.0>/F<60>")
        be:DMsetSD("SOUND", nil, -1, "BGMSTOP", "QS_HURRY", 61)
        be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "AM_OFNI2/F<1.0>/F<0.0>/F<60>")
        be:DMsetSD("SOUND", nil, -1, "BGMSTOP", "AM_OFNI2", 61)
        be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "DM_SERAF", 65)
        be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
        be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<370,40,-340>/V<0,-90,0>")
        be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<390,40,-340>/V<0,-90,0>")
        be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<380,40,-345>/V<0,-90,0>")
        be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<380,40,-335>/V<0,-90,0>")
        funcOpenMessage("mess")
        mswk30401 = "TALKFONT01/font00/I<113>"
        funcOneMessage(mswk30401)
        funcCloseMessage("mess", "demo")
        be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
        be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "DM_SERAF")
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "serademo")
        be:DMsetSD("MODELCTRL", "g_hidingboxz05", 0, "SQ_SWON", 10)
        be:DMsetSD("MODELCTRL", "r_hidingboxz05", 0, "SQ_GO", 340)
        be:DMsetSD("MODELCTRL", "g_hidingboxz05", 0, "SQ_SWOF", 340)
        be:DMsetSD("MODELCTRL", "g_hidingboxz05", 0, "SQ_HIDE", 500)
        be:sd("MODELCTRL", nil, -1, "OFCTRL")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 500)
        be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", 530)
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<2>", 630)
        be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 630)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML02", 630)
        be:DMrun()
    end
end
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
