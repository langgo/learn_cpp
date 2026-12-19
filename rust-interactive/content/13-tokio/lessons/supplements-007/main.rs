#[tokio::main(flavor = "current_thread")]
async fn main() {
    let text = String::from("task");
    let handle = tokio::spawn(async move { text.len() });
    println!("length={}", handle.await.unwrap());
}
