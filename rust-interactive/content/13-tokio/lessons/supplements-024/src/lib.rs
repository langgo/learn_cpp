use std::{future::Future, pin::Pin, time::Duration};
use tokio::sync::{mpsc, oneshot};
#[derive(Debug, PartialEq)]
pub enum Outcome { Done(u32), Failed, TimedOut, Cancelled }
#[derive(Clone, Copy)]
pub enum Action { Run, Timeout, Cancel }
pub type Work = Pin<Box<dyn Future<Output = Result<u32, ()>> + Send>>;
pub struct Job { pub id: u32, pub action: Action, pub work: Work, pub entered: Option<oneshot::Receiver<()>> }
pub async fn processor(mut receiver: mpsc::Receiver<Job>) -> Vec<(u32, Outcome)> {
    let mut results = Vec::new();
    while let Some(job) = receiver.recv().await {
        let state = match job.action {
            Action::Run => {
                let task = tokio::spawn(job.work);
                match task.await.expect("work task panicked") { Ok(value) => Outcome::Done(value), Err(()) => Outcome::Failed }
            }
            Action::Timeout => {
                // 此分支直接拥有工作Future；超时释放它，没有独立后台任务。
                match tokio::time::timeout(Duration::from_millis(20), job.work).await {
                    Ok(Ok(value)) => Outcome::Done(value), Ok(Err(())) => Outcome::Failed, Err(_) => Outcome::TimedOut,
                }
            }
            Action::Cancel => {
                let receipt = job.entered.expect("cancel requires entered receiver");
                let task = tokio::spawn(job.work);
                let entered = receipt.await;
                let cancel_correctly = true;
                if cancel_correctly {
                    task.abort();
                    let joined = task.await;
                    entered.expect("work did not enter");
                    assert!(joined.unwrap_err().is_cancelled());
                } else {
                    // 核心错误实验：丢句柄不取消，返回终态不能冒充已回收。
                    drop(task);
                }
                Outcome::Cancelled
            }
        };
        results.push((job.id, state));
    }
    results.sort_by_key(|row| row.0);
    results
}
