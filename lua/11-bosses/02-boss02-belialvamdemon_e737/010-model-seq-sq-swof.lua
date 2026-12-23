-- bck_f_belvam.lua
-- Called by the sequence SQ_BINDCK of the boss BelialVamdemon, the check whether he is still bound (kept from acting
-- by a player's hit). Once he is not, he goes on with the sequence SQ_SWOF; while he is bound, nothing is changed.
-- What SQ_SWOF shows on him, and what starts SQ_BINDCK, is not known from the scripts.
if be:MDLisStatus(be:MDLgetInfoName(), be:MDLgetRamNo(), "BIND") == 0 then
    be:MDLsetSeq("SQ_SWOF")
else
end
