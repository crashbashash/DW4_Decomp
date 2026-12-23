-- aim_n_agumon.lua
-- Picks the next point Agumon walks to in the lobby: one of four fixed points, always a neighbour of the last one, by
-- chance where there are two. Runs when his model asks where to walk to. The model's HP serves as the number of the
-- point, not as health.

-- One point further along the path; used at its first point.
local addHp = function()
    be:MDLaddHp(1)
end
-- One point on or back, by chance; used at the points in the middle.
local addHp2 = function()
    local random = be:SYSgetRandom(2)
    if random == 0 then
        be:MDLaddHp(1)
    else
        be:MDLaddHp(-1)
    end
end
-- One point back; used at the last point.
local addHp3 = function()
    be:MDLaddHp(-1)
end
-- WPos is the word with which the model asks for the point it is to walk to.
if be:MDLisCallName("WPos") then
    -- The four points: list holds their x, list2 their y (always 40), list3 their z.
    local list = {-30, -80, -80, -30}
    local list2 = {40, 40, 40, 40}
    local list3 = {330, 280, 240, 190}
    -- How many copies of the model have a path here: only one.
    local local_6 = 1
    -- list4: the copy's number. list5: its first point, then the first point after its path, so points 1 to 4.
    local list4 = {0}
    local list5 = {1, 5}
    local local_9
    for i = 1, local_6 do
        local ramNo = be:MDLgetRamNo()
        if list4[i] == ramNo then
            local local_14 = list5[i]
            local local_15 = list5[i + 1] + -1
            -- HP of 100 means that no point has been chosen yet: it is set to the first point, and the step below
            -- then leads to the second.
            if be:MDLgetHp() == 100 then
                be:MDLaddHp(local_14 + -100)
            end
            if be:MDLgetHp() == local_14 then
                addHp()
            elseif be:MDLgetHp() == local_15 then
                addHp3()
            else
                addHp2()
            end
            -- The HP is now the number of the new point, and he is sent there.
            local hp = be:MDLgetHp()
            be:MDLsetWorldPosTarget(list[hp], list2[hp], list3[hp])
            break
        end
    end
end
