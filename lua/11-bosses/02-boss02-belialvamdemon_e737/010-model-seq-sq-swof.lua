-- bck_f_belvam.lua
-- Makes BelialVamdemon play his switch-off sequence when one of his sequences calls for it, unless he is bound at
-- that moment.
if be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 0 then
    be:MDLsetSeq("SQ_SWOF")
else
end
