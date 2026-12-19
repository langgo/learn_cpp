use tokio::sync::mpsc::{self, error::{TryRecvError, TrySendError}};
async fn reserved_delivery(deliver: bool) {
    let (tx, mut rx) = mpsc::channel(1);
    let permit = tx.reserve().await.unwrap();
    rx.close();
    let closed = matches!(tx.try_send("late"), Err(TrySendError::Closed("late")));
    let empty = matches!(rx.try_recv(), Err(TryRecvError::Empty));

    if deliver {
        permit.send("accepted");
    } else {
        drop(permit);
    }

    let mut jobs = Vec::new();
    while let Some(job) = rx.recv().await {
        jobs.push(job);
    }
    let ended = matches!(rx.try_recv(), Err(TryRecvError::Disconnected));
    println!("reserved closed={closed} empty={empty} jobs={jobs:?} ended={ended}");
}

#[tokio::main(flavor = "current_thread")]
async fn main(){reserved_delivery(true).await;reserved_delivery(false).await;}
