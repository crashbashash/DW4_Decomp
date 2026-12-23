-- hit_g_dbutton1.lua
-- Called by the sequence SQ_SWON of the floor button g_dbutton1, when it is switched on. For button 0, the only one
-- start.lua places in this stage, a scene waits until the button is back in its resting sequence and then plays
-- SQ_SWHIT, a hit box of 150 by 150 around it: the button is a trap. matt09.lua powers it on again once its area is
-- empty.
if be:MDLgetRamNo() == 0 then
    -- Waits as long as the button is not yet in SQ_WAIT, so SQ_SWHIT does not cut SQ_SWON short.
    be:DMchkSD("MODELCTRL", "g_dbutton1", 0, "ISSEQNAME", "SQ_WAIT", "!=1")
    be:DMsetSD("MODELCTRL", "g_dbutton1", 0, "SQ_SWHIT")
    be:DMrun()
end
