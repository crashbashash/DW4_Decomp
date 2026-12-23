-- hit_g_rock01z01.lua
-- Runs when the first test rock is hit: unless the hit is a technique of kinds 40040 to 40099 (Freeze, Power Down,
-- sleep, bind and the like) or a scene is playing, every player in the game gets 9,999,999 bit (money) and a message
-- says so. Fire, ice, thunder, dark and poison techniques count like any other blow. The rock itself takes no damage.
if funcTechWazaHitCheck() == 1 then
elseif be:DMgetCount() == 0 then
    be:MDLsetDMGTurn(0)
    be:MDLsetSeq("SQ_SDMG")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    local local_0
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            be:SYSctlBit("SET", playerIndex, 9999999)
        end
    end
    g_npcRamNo = be:MDLgetRamNo()
    g_messPlayerNo = be:BLTgetShootRamNo()
    funcOpenMessage("mess")
    mswk80003 = "TALKFONT01/font00/I<46>"
    funcOneMessage(mswk80003)
    funcCloseMessage("mess")
    be:DMrun()
else
    be:MDLsetDMGTurn(0)
end
