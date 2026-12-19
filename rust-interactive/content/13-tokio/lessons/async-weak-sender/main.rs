use tokio::sync::mpsc;
async fn weak_monitor() {
    let (producer, mut receiver) = mpsc::channel(1);
    let monitor = producer.downgrade();
    let sender = monitor.upgrade().unwrap();
    sender.send("monitor").await.unwrap();
    drop(sender);
    let receipt = receiver.recv().await.unwrap();
    drop(producer);
    let upgraded = monitor.upgrade().is_some();
    println!("weak received={receipt} upgraded={upgraded} ended={}", receiver.recv().await.is_none());
}

#[tokio::main(flavor = "current_thread")]
async fn main(){weak_monitor().await;}
