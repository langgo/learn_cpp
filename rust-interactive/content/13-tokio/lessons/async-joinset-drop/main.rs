use tokio::{sync::oneshot, task::JoinSet};
async fn finishes_after_drop(detach: bool) -> bool {
    let mut jobs = JoinSet::new();
    let (started, ready) = oneshot::channel();
    let (release, waiting) = oneshot::channel();
    let (done, finished) = oneshot::channel();
    jobs.spawn(async move {
        started.send(()).unwrap();
        waiting.await.unwrap();
        done.send(()).unwrap();
    });
    ready.await.unwrap();

    if detach {
        jobs.detach_all();
    }
    drop(jobs);

    if detach {
        release.send(()).unwrap();
        finished.await.is_ok()
    } else {
        let completed = finished.await.is_ok();
        drop(release);
        completed
    }
}

#[tokio::main(flavor = "current_thread")]
async fn main(){println!("drop finished={}", finishes_after_drop(false).await);println!("detach finished={}", finishes_after_drop(true).await);}
