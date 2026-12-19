use axum::{Router,body::{Body,to_bytes},extract::Extension,http::Request,routing::get};
use tower::ServiceExt;
#[derive(Clone)]
struct RequestTag(&'static str);

async fn optional_note(tag: Option<Extension<RequestTag>>) -> &'static str {
    match tag {
        Some(Extension(tag)) => tag.0,
        None => "manual",
    }
}

async fn required_note(Extension(tag): Extension<RequestTag>) -> &'static str {
    tag.0
}

#[tokio::main(flavor="current_thread")]
async fn main(){let app=Router::new().route("/note",get(optional_note)).route("/required",get(required_note));for(path,tag)in[("/note",Some(RequestTag("batch-2"))),("/note",None),("/required",None)]{let mut req=Request::get(path).body(Body::empty()).unwrap();if let Some(tag)=tag{req.extensions_mut().insert(tag);}let r=app.clone().oneshot(req).await.unwrap();let status=r.status().as_u16();if r.status().is_success(){let b=to_bytes(r.into_body(),64).await.unwrap();println!("{path} {status} {}",std::str::from_utf8(&b).unwrap());}else{println!("{path} {status}");}}}
