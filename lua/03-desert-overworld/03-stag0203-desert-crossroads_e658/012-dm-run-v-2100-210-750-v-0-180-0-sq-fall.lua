-- matz02.lua
-- Second crash area of the train ride, at another place on track section 10. When all players are in it, g_soukouz02
-- brakes, g_hundredz06 falls, the camera shakes and every player loses all HP. Then everybody is taken to stag0201,
-- entrance 5. Only place and direction of the falling object differ from matz01.lua.
if be:MATisAllPlayer() == 1 and g_IFLG00 == 10 and be:DMgetCount() == 0 then
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    -- g_soukouz02 was started together with the train by first.lua. What it is is not known.
    be:DMsetSD("MODELCTRL", "g_soukouz02", 0, "SQ_BRAKE")
    -- g_hundredz06 appears two seconds later and falls. What it is is not known.
    be:DMsetSD("MODELCTRL", "g_hundredz06", 0, "GENERATE", "V<2100,210,-750>/V<0,-180,0>/SQ_FALL", 120)
    -- Five shakes, each weaker than the last: 6.0 down to 0.8. What the number 240860 stands for is not known.
    be:DMsetSD("CAMERA", nil, -1, "SHAKE", "240860/F<6.0>/F<3.0>/F<16.0>", 140)
    be:DMsetSD("CAMERA", nil, -1, "SHAKE", "240860/F<4.8>/F<3.0>/F<16.0>", 160)
    be:DMsetSD("CAMERA", nil, -1, "SHAKE", "240860/F<3.2>/F<3.0>/F<16.0>", 180)
    be:DMsetSD("CAMERA", nil, -1, "SHAKE", "240860/F<2.0>/F<3.0>/F<16.0>", 200)
    be:DMsetSD("CAMERA", nil, -1, "SHAKE", "240860/F<0.8>/F<3.0>/F<16.0>", 220)
    be:DMsetSD("MODELCTRL", "g_soukouz02", 0, "SQ_STOP", 280)
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT60", 360)
    local local_0
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            -- Takes far more HP than anybody can have, so every player falls.
            be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<-99999>", 150)
        end
    end
    be:DMsetSD("PLAYER", nil, -1, "SQ_HIDE", 140)
    be:DMsetSD("PLAYER", nil, -1, "SQ_ERAS", 410)
    -- Entrance 5 of stag0201; which spot that is is not shown in this stage.
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<5>", 420)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stag0201", 420)
    be:DMrun()
end
