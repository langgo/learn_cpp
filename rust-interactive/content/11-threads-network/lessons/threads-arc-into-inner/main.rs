use std::{sync::Arc,thread};
fn main(){
    let first=Arc::new(String::from("batch"));let second=Arc::clone(&first);
    let a=thread::spawn(move||Arc::into_inner(first));let b=thread::spawn(move||Arc::into_inner(second));
    let a_result=a.join();let b_result=b.join();
    let mut returned=Vec::new();
    for result in [a_result,b_result]{if let Some(value)=result.expect("worker failed after both joins"){returned.push(value);}}
    assert_eq!(returned.len(),1);println!("returned={returned:?}");
}
