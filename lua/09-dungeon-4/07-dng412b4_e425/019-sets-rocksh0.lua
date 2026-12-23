-- shp_e_mecha5.lua
-- Called by sequences of the enemy e_mecha5 when its shield goes on ('swon', SQ_SWON) or off ('swof', for instance
-- when it appears or in SQ_SWOF). Notes this for copies 0 to 3 in g_Rocksh0 to g_Rocksh3; hit_e_mecha5.lua reads it
-- and lets the enemy react differently to hits while it is 1.

-- On the first call the variables do not exist yet: all shields count as off.
if not g_Rocksh0 then
    g_Rocksh0 = 0
end
if not g_Rocksh1 then
    g_Rocksh1 = 0
end
if not g_Rocksh2 then
    g_Rocksh2 = 0
end
if not g_Rocksh3 then
    g_Rocksh3 = 0
end
local ramNo = be:MDLgetRamNo()
-- Shield on: 1 for this copy.
if be:MDLisCallName("swon") == 1 then
    if ramNo == 0 then
        g_Rocksh0 = 1
    elseif ramNo == 1 then
        g_Rocksh1 = 1
    elseif ramNo == 2 then
        g_Rocksh2 = 1
    elseif ramNo == 3 then
        g_Rocksh3 = 1
    end
-- Shield off: 0 for this copy.
elseif be:MDLisCallName("swof") == 1 then
    if ramNo == 0 then
        g_Rocksh0 = 0
    elseif ramNo == 1 then
        g_Rocksh1 = 0
    elseif ramNo == 2 then
        g_Rocksh2 = 0
    elseif ramNo == 3 then
        g_Rocksh3 = 0
    end
end
