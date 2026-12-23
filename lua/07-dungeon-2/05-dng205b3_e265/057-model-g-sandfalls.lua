-- matt01.lua
-- Runs when a player enters or leaves the small area of the first quicksand: turns the quicksand on there, notes who
-- stands in it, and switches the sandfall model to the range (small, medium, large or none) of the innermost area
-- still occupied. matt04.lua and matt07.lua do the same for its medium and large areas.

-- The helper gets the place of this quicksand. Quicksand pulls the players in; the ranges chosen below only change
-- the sandfall model.
stageLocalFuncQuickSandOn("V<-340.0,10.0,-80.0>")
local local_0
-- local_0 becomes 1 when somebody has just stepped in. It is 0 when players are in the area but none has just
-- entered, and stays empty when nobody is there.
if be:MATisPlayer() == 1 then
    local local_1
    local_0 = 0
    for playerIndex = 0, 3 do
        if be:MATisRidePlayer(playerIndex) ~= 0 then
            local_0 = 1
        end
    end
end
if local_0 == 1 then
    -- g_matRideS0 to S3: 1 while player 0 to 3 stands in the small area. g_matRideM... and g_matRideL... are the same
    -- for the medium and large areas.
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
    -- How many players stand in the small, the medium and the large area.
    local local_1 = g_matRideS0 + g_matRideS1 + g_matRideS2 + g_matRideS3
    local local_2 = g_matRideM0 + g_matRideM1 + g_matRideM2 + g_matRideM3
    local local_3 = g_matRideL0 + g_matRideL1 + g_matRideL2 + g_matRideL3
    -- The smallest occupied area decides. g_nowSeq is the range the model shows now: 0 small, 1 medium, 2 large, 3
    -- none. It keeps a sequence from being started again.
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
        -- Nobody is in any of the three areas. What the ranges look like is not known.
        be:sd("MODELCTRL", "g_sandfalls", 0, "SQ_RANGEX")
        g_nowSeq = 3
    end
else
    -- Nobody has just stepped in: whoever has just left is crossed off, then the range is chosen again in the same
    -- way.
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
