use std::cell::{Ref,RefCell};
struct Config { names:Vec<String>, revision:u32 }
fn main(){
    let config=RefCell::new(Config{names:vec!["north".into()],revision:1});
    let view=Ref::map(config.borrow(),|record|record.names.as_slice());
    println!("view={:?} can_write={}",&*view,config.try_borrow_mut().is_ok());
    drop(view);
    config.borrow_mut().revision=2;
    println!("revision={}",config.borrow().revision);
}
