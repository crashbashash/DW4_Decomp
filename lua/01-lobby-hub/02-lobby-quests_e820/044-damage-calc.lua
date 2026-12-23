-- aim_n_digilff.lua
-- Chooses where the third Digi-Elf (copy 2 of n_digilff) walks next in the lobby. It runs when the model asks for its
-- next point (call name WPos) and sends her to a neighbouring one of three fixed points; from the middle one the
-- direction is random. Her HP only remembers the number of the current point.

-- Three helpers: on to the next point, either way at random, back to the point before.
local addHp = function()
    be:MDLaddHp(1)
end
local addHp2 = function()
    local random = be:SYSgetRandom(2)
    if random == 0 then
        be:MDLaddHp(1)
    else
        be:MDLaddHp(-1)
    end
end
local addHp3 = function()
    be:MDLaddHp(-1)
end
if be:MDLisCallName("WPos") then
    -- The three points: their x, y and z values.
    local list = {130, 20, 60}
    local list2 = {10, 10, 10}
    local list3 = {-35, -35, -10}
    -- How many copies of the model walk about: only one.
    local local_6 = 1
    -- Which copy walks: copy 2. The other Digi-Elves get no target here.
    local list4 = {2}
    -- Where each copy's points begin in the lists; the next entry less 1 is its last point, so 1 to 3.
    local list5 = {1, 4}
    local local_9
    for i = 1, local_6 do
        local ramNo = be:MDLgetRamNo()
        if list4[i] == ramNo then
            local local_14 = list5[i]
            local local_15 = list5[i + 1] + -1
            -- HP 100 means no point has been chosen yet: begin with the copy's first point.
            if be:MDLgetHp() == 100 then
                be:MDLaddHp(local_14 + -100)
            end
            -- At the first point she can only go on, at the last only back; in between chance decides.
            if be:MDLgetHp() == local_14 then
                addHp()
            elseif be:MDLgetHp() == local_15 then
                addHp3()
            else
                addHp2()
            end
            local hp = be:MDLgetHp()
            be:MDLsetWorldPosTarget(list[hp], list2[hp], list3[hp])
            break
        end
    end
end
