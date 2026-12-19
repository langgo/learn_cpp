use tokio::{sync::oneshot, task::JoinSet};
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (release, pending) = oneshot::channel();
    let mut jobs = JoinSet::new();
    jobs.spawn(async move {
        pending.await.unwrap();
        7
    });

    println!("try_none={} is_empty={}", jobs.try_join_next().is_none(), jobs.is_empty());
    tokio::select! {
        early = jobs.join_next() => println!("early={early:?}"),
        () = std::future::ready(()) => println!("checked"),
    }

    release.send(()).unwrap();
    println!("result={}", jobs.join_next().await.unwrap().unwrap());
    println!("empty={}", jobs.join_next().await.is_none());

}
