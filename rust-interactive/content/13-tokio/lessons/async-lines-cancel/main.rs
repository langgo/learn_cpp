use std::future::ready;
use tokio::io::{self, AsyncBufReadExt, AsyncWriteExt, BufReader};
async fn read_after_other_branch() -> io::Result<()> {
    let (reader, mut writer) = io::duplex(64);
    let mut lines = BufReader::new(reader).lines();
    writer.write_all(b"part").await?;
    tokio::select! {
        biased;
        line = lines.next_line() => println!("in select={:?}", line?),
        () = ready(()) => println!("other branch"),
    }
    writer.write_all(b"ial\n").await?;
    drop(writer);
    while let Some(line) = lines.next_line().await? {
        println!("line={line}");
    }
    Ok(())
}

#[tokio::main(flavor = "current_thread")]
async fn main(){read_after_other_branch().await.unwrap();}
