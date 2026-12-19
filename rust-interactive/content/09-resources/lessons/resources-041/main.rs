use std::cell::RefCell;
use std::panic::{catch_unwind,AssertUnwindSafe};
fn main(){
    let value=RefCell::new(5);
    let first=value.borrow();
    let second=value.borrow();
    println!("reads={}+{}",*first,*second);
    drop(first);
    drop(second);
    let result=catch_unwind(AssertUnwindSafe(||{*value.borrow_mut()=9;}));
    println!("conflict={}; value={}",result.is_err(),*value.borrow());
}
