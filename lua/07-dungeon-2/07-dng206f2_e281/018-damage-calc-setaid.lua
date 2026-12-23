-- ahp_e_minotaru.lua
-- Keeps the state of the Minotaurmon's self-healing, separately for each of up to four copies: 0 not yet, 1 begun, 2
-- done. Its sequences call it on entering, while standing and in the healing magic, which gives back half of the
-- maximum HP. hit_e_minotaru.lua reads the state: only at 0 does a hit that leaves it below half HP send it into
-- SQ_SWON.
if not g_lifeaid0 then
    g_lifeaid0 = 0
end
if not g_lifeaid1 then
    g_lifeaid1 = 0
end
if not g_lifeaid2 then
    g_lifeaid2 = 0
end
if not g_lifeaid3 then
    g_lifeaid3 = 0
end
-- 'setaid', from the entrances SQ_ENTR and SQ_NENTR: a Minotaurmon that has just appeared has not healed itself yet.
if be:MDLisCallName("setaid") == 1 then
    if be:MDLgetRamNo() == 0 then
        g_lifeaid0 = 0
    elseif be:MDLgetRamNo() == 1 then
        g_lifeaid1 = 0
    elseif be:MDLgetRamNo() == 2 then
        g_lifeaid2 = 0
    elseif be:MDLgetRamNo() == 3 then
        g_lifeaid3 = 0
    end
-- 'switch', from SQ_WAIT: the healing has begun, so further hits no longer set it off.
elseif be:MDLisCallName("switch") == 1 then
    if be:MDLgetRamNo() == 0 then
        g_lifeaid0 = 1
    elseif be:MDLgetRamNo() == 1 then
        g_lifeaid1 = 1
    elseif be:MDLgetRamNo() == 2 then
        g_lifeaid2 = 1
    elseif be:MDLgetRamNo() == 3 then
        g_lifeaid3 = 1
    end
-- 'aid', from SQ_MAGIC: the healing itself. The state is not asked before the HP are given; it only goes from 1 to 2.
elseif be:MDLisCallName("aid") == 1 then
    be:MDLaddHp(be:MDLgetMHp() / 2)
    if be:MDLgetRamNo() == 0 and g_lifeaid0 == 1 then
        g_lifeaid0 = 2
    elseif be:MDLgetRamNo() == 1 and g_lifeaid1 == 1 then
        g_lifeaid1 = 2
    elseif be:MDLgetRamNo() == 2 and g_lifeaid2 == 1 then
        g_lifeaid2 = 2
    elseif be:MDLgetRamNo() == 3 and g_lifeaid3 == 1 then
        g_lifeaid3 = 2
    end
end
