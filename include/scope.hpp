#pragma once
#include "arena.hpp"
#include "checkpoint.hpp"

namespace Arx{
    class ArenaScope{
        private:
            Arena* arena_;
    ArenaMark mark_;
bool active_=true;
        public:
            //saving the current arena state
            explicit ArenaScope(Arena& arena):arena_(&arena),mark_(arena.mark()){}
            ~ArenaScope() noexcept{
                if(active_){
                    if(active_){
                        (void)arena_->rewind(mark_);
                    }
                }
                ArenaScope(const ArenaScope&)=delete;
                ArenaScope& operator=(const ArenaScope&)=delete;
                    ArenaScope(ArenaScope&&)=delete;
                    ArenaScope& operator=(ArenaScope&&)=delete;
                        void release()noexcept{
                            active_=false;
                        }
                        void rewind_now() noexcept{
                            if(acitve_){
                                (void)arena_->(mark_);
                                active_=false;
                            }
                        }
            }
    };
}
