use std::{future::Future, pin::Pin};
use tokio::sync::{mpsc, oneshot};
#[derive(Debug, PartialEq)]
pub enum Outcome { Done(u32), Failed, TimedOut, Cancelled }
#[derive(Clone, Copy)]
pub enum Action { Run, Timeout, Cancel }
pub type Work = Pin<Box<dyn Future<Output = Result<u32, ()>> + Send>>;
pub struct Job { pub id: u32, pub action: Action, pub work: Work, pub entered: Option<oneshot::Receiver<()>> }
pub async fn processor(_receiver: mpsc::Receiver<Job>) -> Vec<(u32, Outcome)> {
    // TODO：接收调用方提供的工作，直到发送端关闭且队列排空；不能预制ID／终态。
    // TODO：Run创建任务并await回收；Timeout直接拥有工作Future，超时后释放。
    // TODO：Cancel等待entered后abort并await；只有终止回执才能宣称取消。
    // TODO：按ID排序交回结果，保留所有工作资源的回收，支持空输入。
    Vec::new()
}
