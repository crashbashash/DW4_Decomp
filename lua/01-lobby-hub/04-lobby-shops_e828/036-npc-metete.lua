-- n_metete_00.lua
-- Talk with MetalEtemon, started when a player hits him. The first talk is only a greeting and sets flag 35 (he has
-- introduced himself); later ones lead to his junk shop. With flag 575 (quest board chain progress 4) or flag 594
-- (the junk shop has been left once) on, he only talks and the shop is not offered.

-- Flag 594 is set by junkexit.lua when the junk shop is left.
if be:FLGisOn(594) == 0 then
    -- First talk: he only introduces himself. Flag 35 is asked for only in this talk.
    if be:FLGisOn(575) == 0 and be:FLGisOn(35) == 0 then
        funcOpenMessage("talk", "n_metete", "メタルエテモン")
        mswk11191 = "TALKFONT02/font00/I<210>"
        funcOneMessage(mswk11191)
        funcCloseMessage("talk", "n_metete", "メタルエテモン")
        be:DMrun()
        be:FLGset(35, 1)
    elseif be:FLGisOn(575) == 0 and be:FLGisOn(35) == 1 then
        funcOpenMessage("talk", "n_metete", "メタルエテモン")
        mswk11192 = "TALKFONT02/font00/I<210>"
        funcOneMessage(mswk11192)
        -- His talk about what he can make from the bits given to him so far (counter 1). The choice to enter the junk
        -- shop is in bML01012.lua.
        be:DMsetLua("metaete.lua")
        be:DMrun()
    -- He complains that nobody told him of the system inspection and asks to come back later. No script of this stage
    -- sets flag 575.
    elseif be:FLGisOn(575) == 1 then
        funcOpenMessage("talk", "n_metete", "メタルエテモン")
        mswk11193 = "TALKFONT02/font00/I<211>"
        funcOneMessage(mswk11193)
        mswk11194 = "TALKFONT02/font00/I<212>"
        funcOneMessage(mswk11194)
        mswk11195 = "TALKFONT02/font00/I<213>"
        funcOneMessage(mswk11195)
        funcCloseMessage("talk", "n_metete", "メタルエテモン")
        be:DMrun()
    else
        -- The developers' warning that a case of the talk is missing; it shows nothing and is never reached.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- After a visit to the shop: he thanks for the help, is busy making items and asks to come back later. No script of
-- this stage clears flag 594.
elseif be:FLGisOn(594) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_metete", "メタルエテモン")
        mswk11196 = "TALKFONT02/font00/I<214>"
        funcOneMessage(mswk11196)
        mswk11197 = "TALKFONT02/font00/I<215>"
        funcOneMessage(mswk11197)
        mswk11198 = "TALKFONT02/font00/I<216>"
        funcOneMessage(mswk11198)
        funcCloseMessage("talk", "n_metete", "メタルエテモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
