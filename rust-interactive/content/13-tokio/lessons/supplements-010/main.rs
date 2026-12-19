struct Released(Option<tokio::sync::oneshot::Sender<()>>);
impl Drop for Released { fn drop(&mut self) { if let Some(done) = self.0.take() { let _ = done.send(()); } } }
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (release, wait) = tokio::sync::oneshot::channel();
    let (done, receipt) = tokio::sync::oneshot::channel();
    let (cleaned, cleanup) = tokio::sync::oneshot::channel();
    let mark = Released(Some(cleaned));
    let handle = tokio::spawn(async move {
        let _mark = mark;
        if wait.await.is_ok() { let _ = done.send("完成"); }
    });
    drop(handle);
    let permitted = release.send(()).is_ok();
    let completed = receipt.await.ok();
    let released = cleanup.await.is_ok();
    println!("permitted={permitted} completed={completed:?} released={released}");
}
