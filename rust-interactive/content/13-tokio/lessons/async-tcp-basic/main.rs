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
    let result: io::Result<String> = async {
        let mut stream = bounded(TcpStream::connect(address)).await?;
        bounded(stream.write_all(b"ping")).await?;
        let mut reply = [0; 5];
        bounded(stream.read_exact(&mut reply)).await?;
        Ok(String::from_utf8(reply.to_vec()).unwrap())
    }.await;
    if result.is_err() { worker.abort(); }
    let joined = worker.await;
    let reply = result?;
    joined.map_err(io::Error::other)??;
    println!("reply={reply}");
    Ok(())
}
