-- ahp_e_minotaru.lua
-- Keeps for each of up to four Minotarumon how far its self-healing is: 0 not yet, 1 begun, 2 done. Its sequences
-- call it: 'setaid' when it appears sets 0, 'switch' when it stands (SQ_WAIT) sets 1, and 'aid' in SQ_MAGIC gives
-- back half of its maximum HP and turns 1 into 2.

-- One variable for each copy of the enemy, 0 to 3; created at the first call.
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
-- Called from SQ_ENTR and SQ_NENTR: a newly come enemy starts without having healed.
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
-- Called from SQ_WAIT. It sets 1 whatever the state was, so also after a healing.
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
-- Called from SQ_MAGIC. The HP are given in every state; only the change to 2 needs state 1.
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
