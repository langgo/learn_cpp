#[tokio::main(flavor = "current_thread")]
async fn main() {
    println!("入口开始");
    tokio::task::yield_now().await;
    println!("入口完成");
}
