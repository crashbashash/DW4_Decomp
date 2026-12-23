-- shp_e_mecha5.lua
-- Remembers for each of up to four e_mecha5 whether its rock shield is on: g_Rocksh0 to g_Rocksh3, 1 on and 0 off.
-- Its sequences call this with 'swon' in SQ_SWON and with 'swof' when it appears, switches off or loses the shield.
-- hit_e_mecha5.lua reads the variable and lets a shielded enemy react differently to hits.

-- On the first call the variables do not exist yet; they start as off.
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
-- Which copy of the enemy is calling, from 0; each has its own variable.
local ramNo = be:MDLgetRamNo()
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
