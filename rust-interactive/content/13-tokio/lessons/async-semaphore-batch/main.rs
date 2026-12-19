use tokio::sync::{Semaphore, TryAcquireError};
fn main(){
    let batch = Semaphore::new(3);
    let pair = batch.try_acquire_many(2).unwrap();
    println!("batch_busy={}", matches!(batch.try_acquire_many(2), Err(TryAcquireError::NoPermits)));
    let single = batch.try_acquire().unwrap();
    println!("batch_remaining={}", batch.available_permits());
    drop(single);
    drop(pair);
    println!("batch_released={}", batch.available_permits());
    batch.close();
    println!("batch_closed={}", matches!(batch.try_acquire_many(1), Err(TryAcquireError::Closed)));

}
