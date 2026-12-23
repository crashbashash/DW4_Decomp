-- n_gekoa_00.lua
-- Talk with the guard Gekomon, run when a player addresses him. Without all three ID Passes he sends the party away.
-- With them he lets it through: demo00.lua moves him and takes away the invisible wall beside him, and flag 333 keeps
-- the way open on later visits.

-- Flag 902: the party has all three ID Passes (key items 6, 7 and 8). Worked out anew at each talk.
be:FLGset(902, 0)
if be:SYSctlFlagFolder("IS", 6) == 1 and be:SYSctlFlagFolder("IS", 7) == 1 and be:SYSctlFlagFolder("IS", 8) == 1 then
    be:FLGset(902, 1)
end
-- Flag 333: he has let the party through. start.lua then leaves the wall open, startnpc.lua places him a little
-- aside.
if be:FLGisOn(333) == 0 then
    -- First talk of this stay without the passes: the long refusal. g_lFLG00 remembers that it was heard.
    if be:FLGisOn(902) == 0 and g_lFLG00 ~= 1 then
        funcOpenMessage("talk", "n_gekoa", "ばんぺいゲコモン")
        mswk11412 = "TALKFONT02/font00/I<22>"
        funcOneMessage(mswk11412)
        mswk11413 = "TALKFONT02/font00/I<23>"
        funcOneMessage(mswk11413)
        mswk11414 = "TALKFONT02/font00/I<24>"
        funcOneMessage(mswk11414)
        funcCloseMessage("talk", "n_gekoa", "ばんぺいゲコモン")
        be:DMrun()
        g_lFLG00 = 1
    -- Asked again in the same stay without the passes: a shorter refusal.
    elseif be:FLGisOn(902) == 0 and g_lFLG00 == 1 then
        funcOpenMessage("talk", "n_gekoa", "ばんぺいゲコモン")
        mswk11415 = "TALKFONT02/font00/I<25>"
        funcOneMessage(mswk11415)
        mswk11416 = "TALKFONT02/font00/I<24>"
        funcOneMessage(mswk11416)
        funcCloseMessage("talk", "n_gekoa", "ばんぺいゲコモン")
        be:DMrun()
    -- All three passes are there: he counts them and gives way. demo00.lua closes the talk.
    elseif be:FLGisOn(902) == 1 and be:FLGisOn(333) == 0 then
        funcOpenMessage("talk", "n_gekoa", "ばんぺいゲコモン")
        mswk11417 = "TALKFONT02/font00/I<22>"
        funcOneMessage(mswk11417)
        mswk11418 = "TALKFONT02/font00/I<26>"
        funcOneMessage(mswk11418)
        mswk11419 = "TALKFONT02/font00/I<27>"
        funcOneMessage(mswk11419)
        be:DMsetLua("demo00.lua")
        be:DMrun()
        be:FLGset(333, 1)
        -- What flag 0 stands for is not known; no script of this stage asks for it.
        be:FLGset(0, 0)
    -- Never reached: flag 333 is off in this whole part.
    elseif be:FLGisOn(902) == 1 and be:FLGisOn(333) == 1 then
        funcOpenMessage("talk", "n_gekoa", "ばんぺいゲコモン")
        mswk11420 = "TALKFONT02/font00/I<28>"
        funcOneMessage(mswk11420)
        funcCloseMessage("talk", "n_gekoa", "ばんぺいゲコモン")
        be:DMrun()
        be:FLGset(0, 0)
    else
        -- The developers' warning about a gap in the talk's conditions; shows nothing.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The way is open already: he only says that the party may pass.
elseif be:FLGisOn(333) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_gekoa", "ばんぺいゲコモン")
        mswk11421 = "TALKFONT02/font00/I<28>"
        funcOneMessage(mswk11421)
        funcCloseMessage("talk", "n_gekoa", "ばんぺいゲコモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
