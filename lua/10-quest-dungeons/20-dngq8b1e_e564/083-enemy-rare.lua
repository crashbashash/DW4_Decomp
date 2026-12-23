-- hck_e_rare.lua
-- Helper of the enemy e_rare, called from its sequences with one of three words. 'chack' lets it fire only while
-- fewer than three of its shots exist, 'live' notes that its shield is on and the HP it has then, 'set' clears both
-- when it appears, calls or drops the shield. Works for copies 0 to 7.

-- One stored HP value and one shield marker (1 on, 0 off) for each of up to eight copies, created at the first call.
if not g_HP0 then
    g_HP0 = 0
end
if not g_HP1 then
    g_HP1 = 0
end
if not g_HP2 then
    g_HP2 = 0
end
if not g_HP3 then
    g_HP3 = 0
end
if not g_HP4 then
    g_HP4 = 0
end
if not g_HP5 then
    g_HP5 = 0
end
if not g_HP6 then
    g_HP6 = 0
end
if not g_HP7 then
    g_HP7 = 0
end
if not g_shield0 then
    g_shield0 = 0
end
if not g_shield1 then
    g_shield1 = 0
end
if not g_shield2 then
    g_shield2 = 0
end
if not g_shield3 then
    g_shield3 = 0
end
if not g_shield4 then
    g_shield4 = 0
end
if not g_shield5 then
    g_shield5 = 0
end
if not g_shield6 then
    g_shield6 = 0
end
if not g_shield7 then
    g_shield7 = 0
end
local ramNo = be:MDLgetRamNo()
-- From SQ_FIRE: if the shots 0, 1 and 2 all exist, it waits; otherwise it fires. All copies of e_rare share these
-- three.
if be:MDLisCallName("chack") == 1 then
    if be:MDLisLive("x_028eblst01a", 0) == 1 and be:MDLisLive("x_028eblst01a", 1) == 1 and be:MDLisLive("x_028eblst01a", 2) == 1 then
        be:sd("MODELCTRL", "e_rare", ramNo, "SQ_WAIT", 0)
    else
        be:sd("MODELCTRL", "e_rare", ramNo, "SQ_FIRE1", 0)
    end
-- From SQ_SWON, the shield goes on: keeps the HP of this moment. hit_e_rare.lua compares later HP with a stored
-- value.
elseif be:MDLisCallName("live") == 1 then
    if ramNo == 0 then
        g_HP0 = be:MDLgetHp()
        g_shield0 = 1
    elseif ramNo == 1 then
        g_HP1 = be:MDLgetHp()
        g_shield1 = 1
    elseif ramNo == 2 then
        g_HP2 = be:MDLgetHp()
        g_shield2 = 1
    elseif ramNo == 3 then
        g_HP3 = be:MDLgetHp()
        g_shield3 = 1
    elseif ramNo == 4 then
        g_HP4 = be:MDLgetHp()
        g_shield4 = 1
    elseif ramNo == 5 then
        g_HP5 = be:MDLgetHp()
        g_shield5 = 1
    elseif ramNo == 6 then
        g_HP6 = be:MDLgetHp()
        g_shield6 = 1
    elseif ramNo == 7 then
        g_HP7 = be:MDLgetHp()
        g_shield7 = 1
    end
-- From SQ_SWOF (shield off), SQ_ENTR (it appears) and the three call sequences: no shield, no stored HP.
elseif be:MDLisCallName("set") == 1 then
    if ramNo == 0 then
        g_HP0 = 0
        g_shield0 = 0
    elseif ramNo == 1 then
        g_HP1 = 0
        g_shield1 = 0
    elseif ramNo == 2 then
        g_HP2 = 0
        g_shield2 = 0
    elseif ramNo == 3 then
        g_HP3 = 0
        g_shield3 = 0
    elseif ramNo == 4 then
        g_HP4 = 0
        g_shield4 = 0
    elseif ramNo == 5 then
        g_HP5 = 0
        g_shield5 = 0
    elseif ramNo == 6 then
        g_HP6 = 0
        g_shield6 = 0
    elseif ramNo == 7 then
        g_HP7 = 0
        g_shield7 = 0
    end
end
