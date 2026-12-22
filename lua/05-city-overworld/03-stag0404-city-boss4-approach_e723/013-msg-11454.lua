-- n_recorder_00.lua
-- The message of recorder 0, called when a player hits it: opens the message window, shows four pages one after
-- another and closes it again.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11454 = "TALKFONT01/font00/I<14>"
        funcOneMessage(mswk11454)
        mswk11455 = "TALKFONT01/font00/I<15>"
        funcOneMessage(mswk11455)
        mswk11456 = "TALKFONT01/font00/I<16>"
        funcOneMessage(mswk11456)
        mswk11457 = "TALKFONT01/font00/I<17>"
        funcOneMessage(mswk11457)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
