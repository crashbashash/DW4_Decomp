-- matt03.lua
-- Runs when a player enters or leaves the small area of the quicksand. Turns the quicksand on, notes which players
-- stand there, and sets the falling sand to the range of the smallest area (small, middle, large) that is occupied,
-- or to none. matt04.lua and matt05.lua do the same for the middle and the large area.

-- Turns the quicksand on, which pulls players in. The function is not in this file; that the place is the centre of
-- the pull is likely, but not shown here.
stageLocalFuncQuickSandOn("V<-220.0,10.0,-120.0>")
local local_0
if be:MATisPlayer() == 1 then
    local local_1
    -- local_0 becomes 1 when somebody has just entered; otherwise the script was called because somebody left.
    local_0 = 0
    for playerIndex = 0, 3 do
        if be:MATisRidePlayer(playerIndex) ~= 0 then
            local_0 = 1
        end
    end
end
if local_0 == 1 then
    -- Ride means the player has just entered. g_matRideS0 to S3 note for players 1 to 4 whether they stand in the
    -- small area.
    if be:MATisRidePlayer(0) ~= 0 then
        g_matRideS0 = 1
    end
    if be:MATisRidePlayer(1) ~= 0 then
        g_matRideS1 = 1
    end
    if be:MATisRidePlayer(2) ~= 0 then
        g_matRideS2 = 1
    end
    if be:MATisRidePlayer(3) ~= 0 then
        g_matRideS3 = 1
    end
    -- How many players stand in the small, middle and large area. The M and L variables belong to the scripts of the
    -- other two areas.
    local local_1 = g_matRideS0 + g_matRideS1 + g_matRideS2 + g_matRideS3
    local local_2 = g_matRideM0 + g_matRideM1 + g_matRideM2 + g_matRideM3
    local local_3 = g_matRideL0 + g_matRideL1 + g_matRideL2 + g_matRideL3
    -- g_nowSeq is the range the sand model shows now: 0 small, 1 middle, 2 large, 3 none. It keeps the same sequence
    -- from being started again.
    if local_1 ~= 0 then
        if g_nowSeq ~= 0 then
            -- Changes the model of the falling sand. Whether its range also changes the pull on the players is not
            -- known.
            be:sd("MODELCTRL", "g_sandfalls", 0, "SQ_RANGES")
            g_nowSeq = 0
        end
    elseif local_2 ~= 0 then
        if g_nowSeq ~= 1 then
            be:sd("MODELCTRL", "g_sandfalls", 0, "SQ_RANGEM")
            g_nowSeq = 1
        end
    elseif local_3 ~= 0 then
        if g_nowSeq ~= 2 then
            be:sd("MODELCTRL", "g_sandfalls", 0, "SQ_RANGEL")
            g_nowSeq = 2
        end
    elseif g_nowSeq ~= 3 then
        be:sd("MODELCTRL", "g_sandfalls", 0, "SQ_RANGEX")
        g_nowSeq = 3
    end
else
    -- Nobody has just entered: ride-off means the player has just left, so his mark is cleared.
    if be:MATisRideOffPlayer(0) ~= 0 then
        g_matRideS0 = 0
    end
    if be:MATisRideOffPlayer(1) ~= 0 then
        g_matRideS1 = 0
    end
    if be:MATisRideOffPlayer(2) ~= 0 then
        g_matRideS2 = 0
    end
    if be:MATisRideOffPlayer(3) ~= 0 then
        g_matRideS3 = 0
    end
    -- The same choice of range as above, written out a second time by the developers; only the marks were changed
    -- differently before it.
    local local_1 = g_matRideS0 + g_matRideS1 + g_matRideS2 + g_matRideS3
    local local_2 = g_matRideM0 + g_matRideM1 + g_matRideM2 + g_matRideM3
    local local_3 = g_matRideL0 + g_matRideL1 + g_matRideL2 + g_matRideL3
    if local_1 ~= 0 then
        if g_nowSeq ~= 0 then
            be:sd("MODELCTRL", "g_sandfalls", 0, "SQ_RANGES")
            g_nowSeq = 0
        end
    elseif local_2 ~= 0 then
        if g_nowSeq ~= 1 then
            be:sd("MODELCTRL", "g_sandfalls", 0, "SQ_RANGEM")
            g_nowSeq = 1
        end
    elseif local_3 ~= 0 then
        if g_nowSeq ~= 2 then
            be:sd("MODELCTRL", "g_sandfalls", 0, "SQ_RANGEL")
            g_nowSeq = 2
        end
    elseif g_nowSeq ~= 3 then
        be:sd("MODELCTRL", "g_sandfalls", 0, "SQ_RANGEX")
        g_nowSeq = 3
    end
end
