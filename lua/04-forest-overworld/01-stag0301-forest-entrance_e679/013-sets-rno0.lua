-- rot_e_torta.lua
-- Called by sequences of the enemy Torta when its shell goes on (swon, in its attack SQ_ATCK3) or off (swof, when it
-- appears and in SQ_SWOF). It notes this for each of up to four Tortas in g_RNo0 to g_RNo3, which hit_e_torta.lua
-- reads to treat hits differently.

-- Gives the variables a first value of 0, but only one of them at each call.
if not g_RNo0 then
    g_RNo0 = 0
-- g_RN01 is a slip for g_RNo1, which therefore stays unset until Torta 1 itself calls.
elseif not g_RN01 then
    g_RN01 = 0
elseif not g_RNo2 then
    g_RNo2 = 0
elseif not g_RNo3 then
    g_RNo3 = 0
end
-- Shell on: 1 for the Torta that called, by its copy number.
if be:MDLisCallName("swon") == 1 then
    if be:MDLgetRamNo() == 0 then
        g_RNo0 = 1
    elseif be:MDLgetRamNo() == 1 then
        g_RNo1 = 1
    elseif be:MDLgetRamNo() == 2 then
        g_RNo2 = 1
    elseif be:MDLgetRamNo() == 3 then
        g_RNo3 = 1
    end
-- Shell off: back to 0 for that Torta.
elseif be:MDLisCallName("swof") == 1 then
    if be:MDLgetRamNo() == 0 then
        g_RNo0 = 0
    elseif be:MDLgetRamNo() == 1 then
        g_RNo1 = 0
    elseif be:MDLgetRamNo() == 2 then
        g_RNo2 = 0
    elseif be:MDLgetRamNo() == 3 then
        g_RNo3 = 0
    end
end
