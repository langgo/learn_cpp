use std::sync::{Arc, atomic::{AtomicUsize, Ordering}};
use lesson::{Action, Job, Outcome};
use tokio::sync::{mpsc, oneshot};
struct Audit { dropped: Arc<AtomicUsize>, done: Option<oneshot::Sender<()>> }
impl Drop for Audit {
    fn drop(&mut self) { self.dropped.fetch_add(1, Ordering::SeqCst); if let Some(done) = self.done.take() { let _ = done.send(()); } }
}
async fn verify(base: u32, value: u32, show: bool) {
    let (sender, receiver) = mpsc::channel(4);
    let mut expected = Vec::new();
    let mut audits = Vec::new();
    let mut releases = Vec::new();
    for (offset, action, answer) in [(4, Action::Cancel, Ok(99)), (1, Action::Run, Ok(value)), (3, Action::Timeout, Ok(0)), (2, Action::Run, Err(()))] {
        let id = base + offset;
        let started = Arc::new(AtomicUsize::new(0));
        let committed = Arc::new(AtomicUsize::new(0));
        let dropped = Arc::new(AtomicUsize::new(0));
        let (done, finished) = oneshot::channel();
        let audit = Audit { dropped: Arc::clone(&dropped), done: Some(done) };
        let body_started = Arc::clone(&started);
        let body_committed = Arc::clone(&committed);
        let (entered, ready) = oneshot::channel();
        let (release, wait) = oneshot::channel();
        let work = Box::pin(async move {
            let _audit = audit;
            body_started.fetch_add(1, Ordering::SeqCst);
            let _ = entered.send(());
            match action {
                Action::Cancel => { let _ = wait.await; }
                Action::Timeout => { std::future::pending::<()>().await; }
                Action::Run => { tokio::task::yield_now().await; }
            }
            body_committed.fetch_add(1, Ordering::SeqCst);
            answer
        });
        let entered = if matches!(action, Action::Cancel) { Some(ready) } else { drop(ready); None };
        sender.send(Job { id, action, work, entered }).await.unwrap();
        let state = match action { Action::Cancel => Outcome::Cancelled, Action::Timeout => Outcome::TimedOut, Action::Run => match answer { Ok(value) => Outcome::Done(value), Err(()) => Outcome::Failed } };
        expected.push((id, state));
        audits.push((id, action, started, committed, dropped, finished));
        releases.push(release);
    }
    drop(sender);
    let rows = lesson::processor(receiver).await;
    let dropped_at_return: Vec<_> = audits.iter().map(|row| (row.0, row.4.load(Ordering::SeqCst))).collect();
    // 先放行外部保留的闸门，再等Drop通知，错误detach实现也能有界完成并暴露提交。
    for release in releases { let _ = release.send(()); }
    let mut observations = Vec::new();
    for (id, action, started, committed, dropped, finished) in audits {
        let cleanup = tokio::time::timeout(std::time::Duration::from_millis(100), finished).await;
        observations.push((id, action, started.load(Ordering::SeqCst), committed.load(Ordering::SeqCst), dropped.load(Ordering::SeqCst), cleanup));
    }
    expected.sort_by_key(|row| row.0);
    assert_eq!(rows, expected, "终态必须来自本轮注入的ID与工作值");
    for (id, action, started, committed, dropped, cleanup) in observations {
        assert!(cleanup.is_ok(), "工作资源必须有完成的Drop回执 id={id}");
        assert_eq!(started, 1, "必须实际执行输入Future id={id}");
        assert_eq!(dropped, 1, "必须回收工作资源 id={id}");
        let wanted = usize::from(matches!(action, Action::Run));
        assert_eq!(committed, wanted, "取消或超时的工作不得提交结果 id={id}");
    }
    for (id, dropped) in dropped_at_return { assert_eq!(dropped, 1, "处理器返回前必须已回收工作 id={id}"); }
    if show { for (id, outcome) in rows { println!("{id} {outcome:?}"); } }
}
#[tokio::main(flavor = "current_thread")]
async fn main() {
    tokio::time::pause();
    verify(0, 8, true).await;
    verify(40, 23, false).await;
    let (sender, receiver) = mpsc::channel(1);
    drop(sender);
    assert_eq!(lesson::processor(receiver).await, Vec::new());
    println!("verified=two-inputs-and-empty real-work-and-cleanup");
}
