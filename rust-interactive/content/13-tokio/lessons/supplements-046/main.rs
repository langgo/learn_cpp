use tokio::sync::broadcast::{self, error::RecvError};

async fn read_feed(name: &str, mut receiver: broadcast::Receiver<&str>) {
    loop {
        match receiver.recv().await {
            Ok(value) => println!("{name} {value}"),
            Err(RecvError::Lagged(count)) => println!("{name} lagged {count}"),
            Err(RecvError::Closed) => {
                println!("{name} closed");
                break;
            }
        }
    }
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (sender, early) = broadcast::channel(2);
    sender.send("A").unwrap();
    sender.send("B").unwrap();
    let late = sender.subscribe();
    sender.send("C").unwrap();
    sender.send("D").unwrap();
    drop(sender);
    read_feed("early", early).await;
    read_feed("late", late).await;
}
