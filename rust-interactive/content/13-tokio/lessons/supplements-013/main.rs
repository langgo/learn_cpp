use std::time::Duration;
#[tokio::main(flavor = "current_thread")]
async fn main() {
    tokio::time::pause();
    let mut task = tokio::spawn(std::future::pending::<()>());
    match tokio::time::timeout(Duration::from_secs(1), &mut task).await {
        Ok(joined) => { joined.unwrap(); println!("timeout=false completed=true"); }
        Err(_) => {
            println!("timeout=true finished={}", task.is_finished());
            task.abort();
            println!("cancelled={}", task.await.unwrap_err().is_cancelled());
        }
    }
}
