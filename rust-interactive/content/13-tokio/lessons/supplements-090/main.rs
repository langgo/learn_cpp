use tokio::sync::Semaphore;

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let sem = Semaphore::new(2);
    println!("start={}", sem.available_permits());
    println!("big={}", sem.try_acquire_many(3).is_err());
    sem.add_permits(2);
    println!("after={}", sem.available_permits());
    let permit = sem.try_acquire_many(3).unwrap();
    println!("held={}", sem.available_permits());
    drop(permit);
    println!("left={}", sem.available_permits());
}
