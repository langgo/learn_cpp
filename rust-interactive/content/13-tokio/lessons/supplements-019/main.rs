#[tokio::main(flavor = "current_thread")]
async fn main() {
    let (tx, mut rx) = tokio::sync::mpsc::channel::<String>(1);
    tx.send(String::from("first")).await.unwrap();
    let message = String::from("kept");
    let acquired = tokio::select! {
        biased;
        permit = tx.reserve() => { permit.unwrap().send(message.clone()); true },
        () = std::future::ready(()) => false,
    };
    println!("reserved={acquired} retained={message}");
    println!("first={}", rx.recv().await.unwrap());
    tx.reserve().await.unwrap().send(message);
    println!("second={}", rx.recv().await.unwrap());
}
