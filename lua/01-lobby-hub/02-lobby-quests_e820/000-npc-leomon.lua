-- n_leomon_00.lua
-- Talk with Leomon in the lobby, chosen by the chapter: after flag 20 (Leomon is free, Goblin Fortress is done),
-- after Death Valley's boss, or while Dry Land is open and flag 82 is off. In Dry Land's chapter flag 611 switches
-- between two talks.
if be:FLGisOn(2) == 1 and be:FLGisOn(20) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10405 = "TALKFONT02/font00/I<244>"
        funcOneMessage(mswk10405)
        mswk10406 = "TALKFONT02/font00/I<245>"
        funcOneMessage(mswk10406)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10407 = "TALKFONT02/font00/I<246>"
        funcOneMessage(mswk10407)
        mswk10408 = "TALKFONT02/font00/I<247>"
        funcOneMessage(mswk10408)
        mswk10409 = "TALKFONT02/font00/I<248>"
        funcOneMessage(mswk10409)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 and be:FLGisOn(82) == 0 then
    if be:FLGisOn(611) == 0 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10410 = "TALKFONT02/font00/I<249>"
        funcOneMessage(mswk10410)
        mswk10411 = "TALKFONT02/font00/I<250>"
        funcOneMessage(mswk10411)
        mswk10412 = "TALKFONT02/font00/I<251>"
        funcOneMessage(mswk10412)
        mswk10413 = "TALKFONT02/font00/I<252>"
        funcOneMessage(mswk10413)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
        be:FLGset(611, 1)
    elseif be:FLGisOn(611) == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10414 = "TALKFONT02/font00/I<253>"
        funcOneMessage(mswk10414)
        mswk10415 = "TALKFONT02/font00/I<254>"
        funcOneMessage(mswk10415)
        mswk10416 = "TALKFONT02/font00/I<255>"
        funcOneMessage(mswk10416)
        mswk10417 = "TALKFONT02/font00/I<256>"
        funcOneMessage(mswk10417)
        mswk10418 = "TALKFONT02/font00/I<257>"
        funcOneMessage(mswk10418)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
        be:FLGset(611, 0)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
