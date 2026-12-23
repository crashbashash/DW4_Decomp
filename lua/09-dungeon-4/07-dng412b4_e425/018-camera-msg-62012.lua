-- rid_g_dtrailmon.lua
-- Called by the sequence SQ_RIDE of a Trailmon: stops it and asks the players whether they want to ride. If they
-- accept, a camera scene shows the ride and all players get off at the other end: out from the usual side, or back
-- once the far side has been reached. If they decline, it goes on.
local local_0
local ramNo = be:MDLgetRamNo()
local local_2
-- The rail is halted while the question is open; players and enemies stand still and the players' displays are
-- hidden.
be:DMsetSD("MODELCTRL", "r_drail02", ramNo, "ONFREEZE")
be:sd("ENEMY", nil, -1, "OFCTRL")
be:sd("PLAYER", nil, -1, "OFCTRL")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
g_talk = "mess"
g_page = 0
-- Player 1 is the one who chooses.
g_messPlayerNo = 0
-- The two choices: ride the Trailmon, or do not ride.
mswk62012 = "TALKFONT01/font01/I<15>"
mswk62013 = "TALKFONT01/font02/I<16>"
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
funcChoiceMessage(mswk62012, mswk62013)
be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
be:DMswtSD("SELECTCTRL", "i_messcr", 0, "GETSELECT")
-- Ride: all players leave the picture. Copy 0 is the first Trailmon line, copy 1 the second.
be:DMcase(0)
be:DMsetSD("PLAYER", nil, -1, "SQ_EXIT")
if ramNo == 0 then
    -- Mode 2 is a run with a station, the ride out; the station chooses the camera and the rail's sequence.
    if g_r01mode == 2 then
        if g_r01station == 1 then
            -- Frames of this ride (60 a second); the timing of what happens on arrival is counted back from it.
            local_2 = 700
            be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "tr01_go01", 60)
            be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
            be:DMsetSD("MODELCTRL", "r_drail02", 0, "SQ_R1DEMO2")
        elseif g_r01station == 2 then
            local_2 = 580
            be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "tr01_go02", 60)
            be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
            be:DMsetSD("MODELCTRL", "r_drail02", 0, "SQ_R1DEMO4")
        else
            local_2 = 450
            be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "tr01_go03", 60)
            be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
            be:DMsetSD("MODELCTRL", "r_drail02", 0, "SQ_R1DEMO6")
        end
        be:DMsetSD("MODELCTRL", "r_drail02", 0, "OFFREEZE")
        -- The players are put at the far end at once, unseen, and make their entrance near the end of the ride.
        be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<865,100,500>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<875,100,500>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<885,100,500>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<895,100,500>/V<0,0,0>")
        -- Flag 209 is set by matt20.lua when a player is in its area. Until then g_dcap objects 18 to 35 lie at the
        -- far end.
        if be:FLGisOn(209) ~= 1 then
            for ramNo2 = 18, 35 do
                -- The g_dcap objects vanish shortly before the arrival.
                be:DMsetSD("MODELCTRL", "g_dcap", ramNo2, "SQ_DDMG", local_2 + -170)
            end
        end
        be:DMsetSD("PLAYER", nil, -1, "SQ_ENTR", local_2 + -60)
        -- Waits until the camera scene is over, then goes back to the usual camera.
        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
        be:DMsetSD("MODELCTRL", "r_drail02", 0, "SQ_R1DEMO8")
    -- Mode 3 is set by matt20.lua when a player is in its area: the ride goes back.
    elseif g_r01mode == 3 then
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "tr01_back", 60)
        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
        be:DMsetSD("MODELCTRL", "r_drail02", 0, "SQ_R1DEM10")
        be:DMsetSD("MODELCTRL", "r_drail02", 0, "OFFREEZE")
        be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<25,100,500>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<35,100,500>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<45,100,500>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<55,100,500>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, -1, "SQ_ENTR", 610)
        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
        be:DMsetSD("MODELCTRL", "r_drail02", 0, "SQ_R1DEM12")
    end
elseif ramNo == 1 then
    -- The same for the second line, with its own mode and station.
    if g_r02mode == 2 then
        if g_r02station == 1 then
            local_2 = 300
            be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "tr02_go01", 60)
            be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
            be:DMsetSD("MODELCTRL", "r_drail02", 1, "SQ_R2DEMO2")
        elseif g_r02station == 2 then
            local_2 = 460
            be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "tr02_go02", 60)
            be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
            be:DMsetSD("MODELCTRL", "r_drail02", 1, "SQ_R2DEMO4")
        else
            local_2 = 590
            be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "tr02_go03", 60)
            be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
            be:DMsetSD("MODELCTRL", "r_drail02", 1, "SQ_R2DEMO6")
        end
        be:DMsetSD("MODELCTRL", "r_drail02", 1, "OFFREEZE")
        be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<-935,100,100>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<-925,100,100>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<-915,100,100>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<-905,100,100>/V<0,0,0>")
        -- Flag 210 is set by matt21.lua when a player is in its area; g_dcap objects 0 to 17 belong to this line.
        if be:FLGisOn(210) ~= 1 then
            for ramNo2 = 0, 17 do
                be:DMsetSD("MODELCTRL", "g_dcap", ramNo2, "SQ_DDMG", local_2 + -170)
            end
        end
        be:DMsetSD("PLAYER", nil, -1, "SQ_ENTR", local_2 + -60)
        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
        be:DMsetSD("MODELCTRL", "r_drail02", 1, "SQ_R2DEMO8")
    -- The way back on the second line; matt21.lua sets this mode.
    elseif g_r02mode == 3 then
        be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "tr02_back", 60)
        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
        be:DMsetSD("MODELCTRL", "r_drail02", 1, "SQ_R2DEM10")
        be:DMsetSD("MODELCTRL", "r_drail02", 1, "OFFREEZE")
        be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<-695,100,100>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<-685,100,100>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<-675,100,100>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<-665,100,100>/V<0,0,0>")
        be:DMsetSD("PLAYER", nil, -1, "SQ_ENTR", 240)
        be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
        be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
        be:DMsetSD("MODELCTRL", "r_drail02", 1, "SQ_R2DEM12")
    end
end
-- Do not ride: the rail simply goes on.
be:DMcase(1)
be:DMsetSD("MODELCTRL", "r_drail02", ramNo, "OFFREEZE")
be:DMswtEnd()
-- After either answer the displays return, and players and enemies act again.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
be:DMrun()
