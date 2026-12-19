async fn value() -> u32 { 7 }
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let mut total = 1;
    let initial = total;
    total += value().await;
    total += value().await;
    assert_eq!(total, initial + 14);
    println!("total={total}");
}
