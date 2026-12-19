use tokio::io::{AsyncReadExt, AsyncWriteExt};
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (mut client, mut server) = tokio::io::duplex(16);
    client.write_all(b"hello").await.unwrap();
    client.shutdown().await.unwrap();
    let mut buf = Vec::new();
    server.read_to_end(&mut buf).await.unwrap();
    println!("got={}", String::from_utf8(buf).unwrap());
    let mut tail = [0u8; 4];
    let n = server.read(&mut tail).await.unwrap();
    println!("eof_read={n}");
}
