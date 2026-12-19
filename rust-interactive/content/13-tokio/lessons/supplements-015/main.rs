struct Job { id: u32, text: String }
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, mut rx) = tokio::sync::mpsc::channel(1);
    let job = Job { id: 2, text: String::from("parse") };
    tx.send(job).await.unwrap();
    let received = rx.recv().await.unwrap();
    println!("id={} text={}", received.id, received.text);
}
