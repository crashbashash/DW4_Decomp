-- rot_e_torta.lua
-- Remembers for each Torta, copies 0 to 3, whether its shell is on. Its sequence SQ_ATCK3 calls this with 'swon';
-- SQ_ENTR (appearing) and SQ_SWOF call it with 'swof'. hit_e_torta.lua reads the globals: while the shell is on, only
-- technique hits of kinds 40035 to 40039 have an effect, and they switch it off.

-- Each call fills in only one missing global. g_RN01 is a slip for g_RNo1 and is not read by the hit script; it does
-- no harm, as a missing value counts as off.
if not g_RNo0 then
    g_RNo0 = 0
elseif not g_RN01 then
    g_RN01 = 0
elseif not g_RNo2 then
    g_RNo2 = 0
elseif not g_RNo3 then
    g_RNo3 = 0
end
-- Shell on: called during the third attack, SQ_ATCK3.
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
-- Shell off: called when Torta appears and by SQ_SWOF, which a fitting technique hit starts.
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
