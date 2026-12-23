-- matz00.lua
-- Runs when a player enters or leaves this area of the train ride. With all players in it and the train on track
-- section 10, closes the status panels, fades out and takes everybody to stag0201, entrance 4. On any other section
-- but 1, it sets the route back to section 1, so that the ride begins anew. Why this exit uses entrance 4 is not
-- known.

-- g_IFLG00 is the track section the train is on. Section 10 is where it goes, for one, if gate sign 1 was not hit
-- (mate10.lua).
if be:MATisAllPlayer() == 1 and g_IFLG00 == 10 and be:DMgetCount() == 0 then
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_stpnl00", -1, "SQ_CLOSE")
    be:DMsetSD("MODELCTRL", "i_stpnl01", -1, "SQ_CLOSE")
    be:DMsetSD("MODELCTRL", "i_stpnl02", -1, "SQ_CLOSEWN")
    be:DMsetSD("MODELCTRL", "i_stpnl03", -1, "SQ_CLOSEWN")
    be:DMsetSD("MODELCTRL", "i_stpnl04", -1, "SQ_CLOSEWN")
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT60")
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<4>", 100)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stag0201", 100)
    be:DMrun()
-- Also reached on section 10 when a scene is already playing.
elseif be:MATisAllPlayer() == 1 and g_IFLG00 ~= 1 then
    g_IFLG00 = 1
    -- g_IFLG01 is the choice at the next junction: 1 straight on, 2 turn off. g_IFLG02 is the section the train came
    -- from, 0 for none.
    g_IFLG01 = 1
    g_IFLG02 = 0
end
