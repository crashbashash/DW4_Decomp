-- hit_g_atcksabtnz02.lua
-- Works out a player's hit on a g_atcksabtnz02 object: techniques like Freeze, sleep or bind do nothing; other hits,
-- fire, ice, thunder, dark and poison techniques included, take 50 HP; a charged blow plays the large reaction
-- SQ_DDMG at once. Each time that reaction plays, the object gets 100 HP back, so it can be hit again. What the
-- object is and what its reaction sets off is not shown in this stage's scripts.
be:MDLsetDMGTurn(0)
-- Only techniques like Freeze, Power Down, sleep or bind (kinds 40040 to 40099): the branch is empty, so they have no
-- effect. Fire, ice, thunder, dark and poison ones hit like any other blow.
if funcTechWazaHitCheck() == 1 then
-- 0 means it was not a charged blow, so an ordinary hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- SQ_DDMG is usually the sequence in which a model breaks up. Here the HP are filled up again right after it;
        -- the reason is not known.
        be:MDLsetSeq("SQ_DDMG")
        be:MDLaddHp(100)
    end
-- A charged blow: no HP are taken, the large reaction comes at once.
else
    be:MDLsetSeq("SQ_DDMG")
    be:MDLaddHp(100)
end
