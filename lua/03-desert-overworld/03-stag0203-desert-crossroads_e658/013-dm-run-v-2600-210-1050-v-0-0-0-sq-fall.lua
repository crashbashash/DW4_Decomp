-- matz03.lua
-- Crash area of the train ride. The first time all players are in it, checks for track section 10; if so, g_soukouz02
-- brakes, g_hundredz06 falls, the camera shakes, every player loses all HP and all go to stag0201, entrance 5. The
-- first pass uses the area up even without a crash, as g_matzon is then set; why is not known.
if be:MATisAllPlayer() == 1 and g_matzon ~= 1 then
    -- g_IFLG00 is the track section the train is on.
    if g_IFLG00 == 10 and be:DMgetCount() == 0 then
        be:sd("PLAYER", nil, -1, "OFCTRL")
        be:sd("ENEMY", nil, -1, "OFCTRL")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
        -- g_soukouz02 brakes here and stops later in the scene; the train the junctions steer is r_trainz02. What
        -- g_soukouz02 and g_hundredz06 show is not known.
        be:DMsetSD("MODELCTRL", "g_soukouz02", 0, "SQ_BRAKE")
        be:DMsetSD("MODELCTRL", "g_hundredz06", 0, "GENERATE", "V<2600,210,-1050>/V<0,0,0>/SQ_FALL", 120)
        -- The impact: five shocks of the camera, each weaker than the one before.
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
                -- Takes all HP from everybody shortly after the first shock; the players are hidden just before it.
                be:sd("GAMERAM", nil, 0, "ADDHP", "I<" .. playerIndex .. ">/I<-99999>", 150)
            end
        end
        be:DMsetSD("PLAYER", nil, -1, "SQ_HIDE", 140)
        be:DMsetSD("PLAYER", nil, -1, "SQ_ERAS", 410)
        be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<5>", 420)
        be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stag0201", 420)
        be:DMrun()
    end
    -- Set on any section, so a later pass on section 10 does not crash here while it stays 1.
    g_matzon = 1
end
