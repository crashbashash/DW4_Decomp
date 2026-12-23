-- hit_g_junkconsz05.lua
-- Runs when a player hits the console g_junkconsz05, which opens the gate to the Protection System. With flag 329 on,
-- the start key is accepted: flag 321 is set, the console goes off and the invisible wall there can be passed. With
-- flag 329 off, a message only says that the console is out of service.
be:MDLsetDMGTurn(0)
-- Flag 329: the console may be used. No script of this stage sets it.
if be:FLGisOn(329) == 1 then
    if be:MDLgetHp() > 0 then
        -- Takes the console's hit points, so that it works only once.
        be:MDLaddHp(-100)
        -- Flag 321: the gate is open. start.lua asks for it, so that console and wall are already off on later
        -- visits.
        be:FLGset(321, 1)
        if be:DMgetCount() == 0 then
            -- The player who hit the console; the message window belongs to him.
            g_messPlayerNo = be:BLTgetShootRamNo()
            be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
            be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
            be:sd("PLAYER", nil, -1, "OFCTRL")
            be:sd("ENEMY", nil, -1, "OFCTRL")
            funcOpenMessage("mess")
            -- The message says that the key is accepted and the gate to the Protection System opens.
            mswk64003 = "TALKFONT01/font00/I<28>"
            funcOneMessage(mswk64003)
            funcCloseMessage("mess", "demo")
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            -- The console switches off and the invisible wall hitjunkconsz05 lets the players through.
            be:DMsetSD("MODELCTRL", "g_junkconsz05", 0, "SQ_SWOF")
            be:DMsetSD("HITLANDMODEL", "hitjunkconsz05", 0, "OFFHIT")
            be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 90)
            be:DMrun()
        end
    end
-- Not usable yet: only the message about the inspection, and the console can be hit again.
elseif be:FLGisOn(329) == 0 and be:DMgetCount() == 0 then
    g_messPlayerNo = be:BLTgetShootRamNo()
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    funcOpenMessage("mess")
    mswk64002 = "TALKFONT01/font00/I<29>"
    funcOneMessage(mswk64002)
    funcCloseMessage("mess")
    be:DMrun()
end
