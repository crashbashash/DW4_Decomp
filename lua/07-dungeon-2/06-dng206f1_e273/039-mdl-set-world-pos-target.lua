-- aim_e_minotaru.lua
-- Called by Minotarumon's sequences when it needs a place to walk to: of four fixed points, the one nearest to it
-- becomes its target position. They are the places where start.lua puts the four pots (g_dpot 0 to 3); why it heads
-- there is not known.

-- WPos is the word with which a sequence asks where to walk to. Which sequence of Minotarumon does so is not known.
if be:MDLisCallName("WPos") then
    local local_0 = 4
    -- Four points, one after another, each as x, y, z; local_0 is how many there are.
    local list = {-165, 10, 135, -75, 10, 135, -365, 10, -265, -275, 10, -265}
    local local_2
    local local_3
    local local_4
    for i = 1, local_0 do
        -- Where x, y and z of point i stand in the list.
        local local_8 = (i + -1) * 3 + 1
        local local_9 = (i + -1) * 3 + 2
        local local_10 = (i + -1) * 3 + 3
        local distanceSquare = be:MDLgetKyoriSquare(list[local_8], list[local_9], list[local_10])
        -- Keeps the shortest distance so far (local_2, squared) and the number of that point (local_3).
        if i == 1 or distanceSquare < local_2 then
            local_2 = distanceSquare
            local_3 = i
        end
    end
    -- The same reckoning for the nearest point, which is then set as the target.
    local local_5 = (local_3 + -1) * 3 + 1
    local local_6 = (local_3 + -1) * 3 + 2
    local local_7 = (local_3 + -1) * 3 + 3
    be:MDLsetWorldPosTarget(list[local_5], list[local_6], list[local_7])
end
