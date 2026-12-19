use std::{io,time::Duration};
use tokio::task::JoinHandle;
pub async fn finish_server(mut server: JoinHandle<io::Result<()>>) -> io::Result<()> {
    match tokio::time::timeout(Duration::from_millis(500), &mut server).await {
        Ok(joined) => joined.map_err(io::Error::other)?,
        Err(_) => { server.abort(); let _ = server.await; Err(io::Error::new(io::ErrorKind::TimedOut,"graceful shutdown budget exceeded")) }
    }
}
