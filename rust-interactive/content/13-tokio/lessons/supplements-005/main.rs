#[tokio::main(flavor = "current_thread")]
async fn main() {
    let text = String::from("owned");
    let future = async move { text.len() };
    println!("length={}", future.await);
}
