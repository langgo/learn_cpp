use std::{marker::PhantomData,rc::Rc};
struct Owning<T>{value:i32,_marker:PhantomData<T>}
struct NotSend{_marker:PhantomData<Rc<()>>}
fn require_send<T:Send>(){}
fn main(){
    let item:Owning<String>=Owning{value:7,_marker:PhantomData};
    require_send::<Owning<String>>();
    println!("value={} marker_empty={} not_send_empty={}",item.value,std::mem::size_of::<PhantomData<String>>()==0,std::mem::size_of::<NotSend>()==0);
}
