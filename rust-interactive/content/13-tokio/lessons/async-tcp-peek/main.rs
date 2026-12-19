use std::{io, time::Duration};
use tokio::{io::{AsyncReadExt, AsyncWriteExt}, net::{TcpListener, TcpStream}};
async fn bounded<F: std::future::Future<Output=io::Result<T>>, T>(work: F) -> io::Result<T> {
    tokio::time::timeout(Duration::from_millis(500), work).await.map_err(|_| io::Error::new(io::ErrorKind::TimedOut, "local network budget"))?
}
async fn server(listener: TcpListener, count: usize) -> io::Result<()> {
    for _ in 0..count {
        let (mut socket, _) = bounded(listener.accept()).await?;
        let mut request = [0; 4];
        bounded(socket.read_exact(&mut request)).await?;
        bounded(socket.write_all(b"pong!")).await?;
        bounded(socket.shutdown()).await?;
    }
    Ok(())
}
#[tokio::main(flavor = "current_thread")]
async fn main() -> io::Result<()> {
    let listener = TcpListener::bind("127.0.0.1:0").await?;
    let address = listener.local_addr()?;
    let worker = tokio::spawn(server(listener, 1));
    let result: io::Result<()> = async {
        let mut stream = bounded(TcpStream::connect(address)).await?;
        bounded(stream.write_all(b"ping")).await?;
        let mut peeked = [0u8; 4];
        let n = bounded(stream.peek(&mut peeked)).await?;
        let mut read_back = [0u8; 5];
        bounded(stream.read_exact(&mut read_back)).await?;
        if n == 0 || n > peeked.len() || peeked[..n] != read_back[..n] {
            return Err(io::Error::new(io::ErrorKind::InvalidData, "peek prefix mismatch"));
        }
        println!("peek_prefix_preserved=true requested={}", peeked.len());
        println!("read={}", String::from_utf8(read_back.to_vec()).unwrap());
        Ok(())
    }.await;
    if result.is_err() { worker.abort(); }
    let joined = worker.await;
    result?;
    joined.map_err(io::Error::other)??;
    Ok(())
}
