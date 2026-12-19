use std::sync::Arc;
use tokio::sync::Semaphore;

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let slots = Arc::new(Semaphore::new(1));
    let permit = Arc::clone(&slots).acquire_owned().await.unwrap();
    println!("another={}", Arc::clone(&slots).try_acquire_owned().is_ok());

    tokio::spawn(async move { drop(permit) }).await.unwrap();
    println!("returned={}", slots.available_permits());

    slots.close();
    println!("closed={}", slots.acquire_owned().await.is_err());

}
