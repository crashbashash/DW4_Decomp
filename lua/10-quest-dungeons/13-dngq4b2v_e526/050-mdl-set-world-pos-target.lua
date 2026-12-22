-- aim_e_minotaru.lua
-- Gives a Minotarumon its target place: when called as 'WPos', picks the nearest of four fixed points, which are the
-- places where the stage's four pots (g_dpot) stand.
if be:MDLisCallName("WPos") then
    local local_0 = 4
    local list = {105, 10, -45, 105, 10, 45, -105, 10, -485, -15, 10, -485}
    local local_2
    local local_3
    local local_4
    for i = 1, local_0 do
        local local_8 = (i + -1) * 3 + 1
        local local_9 = (i + -1) * 3 + 2
        local local_10 = (i + -1) * 3 + 3
        local distanceSquare = be:MDLgetKyoriSquare(list[local_8], list[local_9], list[local_10])
        if i == 1 or distanceSquare < local_2 then
            local_2 = distanceSquare
            local_3 = i
        end
    end
    local local_5 = (local_3 + -1) * 3 + 1
    local local_6 = (local_3 + -1) * 3 + 2
    local local_7 = (local_3 + -1) * 3 + 3
    be:MDLsetWorldPosTarget(list[local_5], list[local_6], list[local_7])
end
