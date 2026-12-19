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
    let worker = tokio::spawn(server(listener, 2));
    let result: io::Result<()> = async {
        let mut stream = bounded(TcpStream::connect(address)).await?;
        let (mut reader, mut writer) = stream.split();
        bounded(writer.write_all(b"ping")).await?;
        let mut reply = [0; 5];
        bounded(reader.read_exact(&mut reply)).await?;
        println!("split={}", String::from_utf8(reply.to_vec()).unwrap());
        let stream = bounded(TcpStream::connect(address)).await?;
        let (mut reader, mut writer) = stream.into_split();
        let write_task = tokio::spawn(async move { bounded(writer.write_all(b"ping")).await });
        let read_result = bounded(reader.read_exact(&mut reply)).await;
        let write_result = write_task.await;
        read_result?;
        write_result.map_err(io::Error::other)??;
        println!("owned={}", String::from_utf8(reply.to_vec()).unwrap());
        Ok(())
    }.await;
    if result.is_err() { worker.abort(); }
    let joined = worker.await;
    result?;
    joined.map_err(io::Error::other)??;
    Ok(())
}
