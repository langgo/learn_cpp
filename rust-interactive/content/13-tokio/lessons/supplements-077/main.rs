#[tokio::main(flavor = "current_thread")]
async fn main() {
    let h = tokio::task::spawn_blocking(|| 21 * 2);
    println!("spawn_blocking = {}", h.await.unwrap());
    let done = tokio::task::block_in_place(|| 1 + 1);
    println!("block_in_place = {done}");
}
