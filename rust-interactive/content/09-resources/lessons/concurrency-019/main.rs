use std::sync::Arc;
fn main(){
    let first=Arc::new(String::from("retained"));
    let second=Arc::clone(&first);
    let first_attempt=Arc::try_unwrap(first);
    let second_attempt=Arc::try_unwrap(second);
    println!("try_unwrap failed={} {}",first_attempt.is_err(),second_attempt.is_err());
    let first=Arc::new(String::from("batch"));
    let second=Arc::clone(&first);
    let first_result=Arc::into_inner(first);
    let second_result=Arc::into_inner(second);
    println!("returned={first_result:?} {second_result:?}");
}
