use tokio::{sync::mpsc, task::{self, JoinError}};

fn wait_receipt(mut receiver: mpsc::Receiver<&'static str>) -> Option<&'static str> {
    receiver.blocking_recv()
}

async fn receive(receiver: mpsc::Receiver<&'static str>) -> Result<Option<&'static str>, JoinError> {
    task::spawn_blocking(move || wait_receipt(receiver)).await
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (started, receipt) = tokio::sync::oneshot::channel();
    let (release, wait) = std::sync::mpsc::channel();
    let task = tokio::task::spawn_blocking(move || {
        let _ = started.send(());
        wait.recv_timeout(std::time::Duration::from_millis(750)).expect("bounded release");
        (1..=4).sum::<u32>()
    });
    let started = receipt.await;
    task.abort();
    let released = release.send(());
    let joined = task.await;
    started.unwrap();
    released.unwrap();
    println!("result={}", joined.unwrap());

    let (sender, receiver) = mpsc::channel(1);
    sender.try_send("accepted").unwrap();
    drop(sender);
    println!("received={:?}", receive(receiver).await.unwrap());
    let (sender, receiver) = mpsc::channel(1);
    drop(sender);
    println!("closed={:?}", receive(receiver).await.unwrap());
}
