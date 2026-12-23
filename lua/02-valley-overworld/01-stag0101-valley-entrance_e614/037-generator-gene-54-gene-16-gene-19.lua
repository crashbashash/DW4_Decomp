-- fir_g_numez01.lua
-- Runs each time one of the three g_numez01 devices fires (its sequence SQ_FIRE): the enemy group of that device
-- begins anew, so more enemies come. The shots of all three are counted together; with the 8th, or the 6th when three
-- or four play, all three devices are switched off.

-- One or two players: 8 shots in all. The chain below is a counter, and each shot sets the next of g_IFLG20 to
-- g_IFLG27.
if be:SYSgetPlayerNinzu() == 1 or be:SYSgetPlayerNinzu() == 2 then
    if g_IFLG20 ~= 1 then
        g_IFLG20 = 1
        -- Which device has fired: 0 has enemy group 54, 1 has 16, 2 has 19. RESTART begins the group anew, even a
        -- finished one.
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    elseif g_IFLG20 == 1 and g_IFLG21 ~= 1 then
        g_IFLG21 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    elseif g_IFLG20 == 1 and g_IFLG21 == 1 and g_IFLG22 ~= 1 then
        g_IFLG22 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    elseif g_IFLG20 == 1 and g_IFLG21 == 1 and g_IFLG22 == 1 and g_IFLG23 ~= 1 then
        g_IFLG23 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    elseif g_IFLG20 == 1 and g_IFLG21 == 1 and g_IFLG22 == 1 and g_IFLG23 == 1 and g_IFLG24 ~= 1 then
        g_IFLG24 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    elseif g_IFLG20 == 1 and g_IFLG21 == 1 and g_IFLG22 == 1 and g_IFLG23 == 1 and g_IFLG24 == 1 and g_IFLG25 ~= 1 then
        g_IFLG25 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    elseif g_IFLG20 == 1 and g_IFLG21 == 1 and g_IFLG22 == 1 and g_IFLG23 == 1 and g_IFLG24 == 1 and g_IFLG25 == 1 and g_IFLG26 ~= 1 then
        g_IFLG26 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    -- The 8th and last shot: its group still comes, and all three devices are switched off 75 frames (1.25 seconds)
    -- later.
    elseif g_IFLG20 == 1 and g_IFLG21 == 1 and g_IFLG22 == 1 and g_IFLG23 == 1 and g_IFLG24 == 1 and g_IFLG25 == 1 and g_IFLG26 == 1 and g_IFLG27 ~= 1 then
        g_IFLG27 = 1
        be:sd("MODELCTRL", "g_numez01", 0, "SQ_POWEROF", 75)
        be:sd("MODELCTRL", "g_numez01", 1, "SQ_POWEROF", 75)
        be:sd("MODELCTRL", "g_numez01", 2, "SQ_POWEROF", 75)
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    end
-- Three or four players: the same count, but only 6 shots.
elseif be:SYSgetPlayerNinzu() == 3 or be:SYSgetPlayerNinzu() == 4 then
    if g_IFLG20 ~= 1 then
        g_IFLG20 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    elseif g_IFLG20 == 1 and g_IFLG21 ~= 1 then
        g_IFLG21 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    elseif g_IFLG20 == 1 and g_IFLG21 == 1 and g_IFLG22 ~= 1 then
        g_IFLG22 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    elseif g_IFLG20 == 1 and g_IFLG21 == 1 and g_IFLG22 == 1 and g_IFLG23 ~= 1 then
        g_IFLG23 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    elseif g_IFLG20 == 1 and g_IFLG21 == 1 and g_IFLG22 == 1 and g_IFLG23 == 1 and g_IFLG24 ~= 1 then
        g_IFLG24 = 1
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    -- The 6th and last shot: all three devices are switched off.
    elseif g_IFLG20 == 1 and g_IFLG21 == 1 and g_IFLG22 == 1 and g_IFLG23 == 1 and g_IFLG24 == 1 and g_IFLG25 ~= 1 then
        g_IFLG25 = 1
        be:sd("MODELCTRL", "g_numez01", 0, "SQ_POWEROF", 75)
        be:sd("MODELCTRL", "g_numez01", 1, "SQ_POWEROF", 75)
        be:sd("MODELCTRL", "g_numez01", 2, "SQ_POWEROF", 75)
        if be:MDLgetRamNo() == 0 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-54")
        elseif be:MDLgetRamNo() == 1 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-16")
        elseif be:MDLgetRamNo() == 2 then
            be:sd("GENERATER", nil, -1, "RESTART", "GENE-19")
        end
    end
end
